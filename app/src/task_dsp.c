/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Adquisicion (TIM3 + ADC1 + DMA) y procesamiento espectral (FHT, magnitudes y bandas).
 */

/********************** inclusions *******************************************/
/* Standard includes */
#include <string.h>

/* Project includes */
#include "main.h"

/* DSP & Application includes */
#include "board.h"
#include "app.h"
#include "app_types.h"
#include "fht.h"
#include "bands.h"
#include "task_system_attribute.h"
#include "task_system_interface.h"
#include "task_matrix_attribute.h"
#include "task_lcd_attribute.h"
#include "task_bt_attribute.h"
#include "task_dsp_attribute.h"
#include "task_dsp.h"

/********************** macros and definitions *******************************/
#define DEL_DSP_MIN             0ul
#define DSP_DMA_BUF_LEN         (N_FHT * 2u)    /* 512 muestras (2 bloques de 256) */

/* Umbrales ADC 12 bits (0..4095) e histeresis de clipping */
#define DSP_ADC_MIN_SAT         12u
#define DSP_ADC_MAX_SAT         4083u
#define DSP_SAT_SAMPLES_TH      6u
#define DSP_CLIP_SET_BLOCKS     3u              /* Bloques saturados para activar falla */
#define DSP_CLIP_CLR_BLOCKS     8u              /* Bloques limpios para liberar falla */
#define DSP_ADC_DC_OFFSET       2048

/********************** internal data declaration ****************************/

/********************** internal functions declaration ***********************/
static bool dsp_eval_block_saturation(const uint16_t *p_block);
static void dsp_update_clipping_hysteresis(bool block_saturated);
static void dsp_run_spectrum_pipeline(const uint16_t *p_block);
static void task_dsp_statechart(void);

/********************** internal data definition *****************************/
const char *p_task_dsp   = "Task DSP (FHT & Clipping)";
const char *p_task_dsp_  = "Non-Blocking Code";
const char *p_task_dsp__ = "(Update by Time Code, period = 1mS)";

/* Handles generados por CubeMX */
extern ADC_HandleTypeDef hadc1;
extern TIM_HandleTypeDef htim3;

/* Buffer circular DMA exportado en task_dsp.h */
uint16_t adc_dma_buffer[DSP_DMA_BUF_LEN];

/* Buffers de procesamiento FHT */
static int16_t fht_in[N_FHT];
static int16_t fht_out[N_FHT];

/* Estado interno de la tarea */
static volatile bool dma_half_flag = false;
static volatile uint8_t dma_half_idx = 0u;
static bool block_pending = false;
static bool discard_next_block = false;

static task_dsp_modo_t current_modo = DSP_MODO_PAUSA;
static bool flag_clipping = false;
static uint8_t sat_block_cnt = 0u;
static uint8_t clean_block_cnt = 0u;
static uint32_t bloques_perdidos = 0u;

static espectro_t espectro_actual;

/********************** internal functions definition ************************/
static bool dsp_eval_block_saturation(const uint16_t *p_block)
{
    uint16_t i;
    uint16_t sat_cnt = 0u;

    for (i = 0u; N_FHT > i; i++)
    {
        if ((DSP_ADC_MIN_SAT >= p_block[i]) || (DSP_ADC_MAX_SAT <= p_block[i]))
        {
            sat_cnt++;
            if (DSP_SAT_SAMPLES_TH <= sat_cnt)
            {
                return true;
            }
        }
    }

    return false;
}

static void dsp_update_clipping_hysteresis(bool block_saturated)
{
    if (true == block_saturated)
    {
        clean_block_cnt = 0u;
        if (DSP_CLIP_SET_BLOCKS > sat_block_cnt)
        {
            sat_block_cnt++;
        }

        if ((false == flag_clipping) && (DSP_CLIP_SET_BLOCKS <= sat_block_cnt))
        {
            flag_clipping = true;
            put_event_task_system(EV_SYS_CLIPPING_CRITICO);
        }
    }
    else
    {
        sat_block_cnt = 0u;
        if (DSP_CLIP_CLR_BLOCKS > clean_block_cnt)
        {
            clean_block_cnt++;
        }

        if ((true == flag_clipping) && (DSP_CLIP_CLR_BLOCKS <= clean_block_cnt))
        {
            flag_clipping = false;
            put_event_task_system(EV_SYS_SENAL_EN_RANGO);
        }
    }
}

static void dsp_run_spectrum_pipeline(const uint16_t *p_block)
{
    uint16_t i;
    int32_t sample;
    uint8_t ganancia;
    uint8_t perfil;

    /* Leer ganancia y perfil activos desde task_system_dta_list[NORMAL] */
    ganancia = (0u == task_system_dta_list[0].ganancia) ? 1u : task_system_dta_list[0].ganancia;
    perfil   = task_system_dta_list[0].perfil;

    /* 1. Centrar en 0 (quitar offset DC de 1.65 V -> 2048) y aplicar ganancia */
    for (i = 0u; N_FHT > i; i++)
    {
        sample = ((int32_t)p_block[i] - DSP_ADC_DC_OFFSET) * (int32_t)ganancia;

        if (32767 < sample)
        {
            sample = 32767;
        }
        else if (-32768 > sample)
        {
            sample = -32768;
        }

        fht_in[i] = (int16_t)sample;
    }

    /* 2. Ejecutar FHT en Q15, magnitudes y 8 bandas directamente sobre espectro_actual */
    FHT_256_Calc(fht_in, fht_out);
    FHT_Obtener_Magnitud_Aprox(fht_out, espectro_actual.mag, N_BINS_UTILES);
    Bands_Calc(espectro_actual.mag, N_BINS_UTILES, espectro_actual.nivel);

    /* 3. Calcular frecuencia pico y su bin correspondiente */
    espectro_actual.freq_pico_hz = Bands_Get_Peak_Freq(espectro_actual.mag,
                                                       N_BINS_UTILES,
                                                       FS_HZ,
                                                       N_FHT);
    espectro_actual.bin_pico = (uint16_t)(((uint32_t)espectro_actual.freq_pico_hz * N_FHT) / FS_HZ);

    /* 4. Enviar resultados a los actuadores de salida y notificar a task_system */
    put_actuator_matrix_bands(espectro_actual.nivel);
    put_actuator_lcd_normal_data(espectro_actual.freq_pico_hz, perfil);
    put_actuator_bt_telemetry(espectro_actual.freq_pico_hz, espectro_actual.nivel);

    put_event_task_system(EV_SYS_DSP_DONE);
}

static void task_dsp_statechart(void)
{
    const uint16_t *p_block;
    bool sat;

    /* 1. Capturar flag levantado por la ISR de DMA (app_callbacks.c) */
    if (true == dma_half_flag)
    {
        dma_half_flag = false;

        if (true == discard_next_block)
        {
            discard_next_block = false;
            return;
        }

        if (DSP_MODO_PAUSA != current_modo)
        {
            block_pending = true;
            put_event_task_system(EV_SYS_BUF_READY);
        }
    }

    /* 2. Procesar bloque pendiente segun modo activo */
    if ((true == block_pending) && (DSP_MODO_PAUSA != current_modo))
    {
        block_pending = false;
        p_block = (0u == dma_half_idx) ? &adc_dma_buffer[0] : &adc_dma_buffer[N_FHT];

        /* Evaluar saturacion e histeresis tanto en ANALISIS como en MONITOREO */
        sat = dsp_eval_block_saturation(p_block);
        dsp_update_clipping_hysteresis(sat);

        if (DSP_MODO_ANALISIS == current_modo)
        {
            dsp_run_spectrum_pipeline(p_block);
        }
    }
}

/********************** hooks for task_dsp_interface.c *********************/
void task_dsp_set_isr_half(uint8_t mitad)
{
    if (true == dma_half_flag)
    {
        bloques_perdidos++;
    }

    dma_half_idx  = (0u == mitad) ? 0u : 1u;
    dma_half_flag = true;
}

void task_dsp_set_modo_interno(task_dsp_modo_t modo)
{
    if (current_modo == modo)
    {
        return;
    }

    if (DSP_MODO_PAUSA == modo)
    {
        HAL_TIM_Base_Stop(&htim3);
        dma_half_flag = false;
        block_pending = false;
    }
    else if (DSP_MODO_PAUSA == current_modo)
    {
        /* Al volver de PAUSA se descarta el primer bloque transitorio */
        discard_next_block = true;
        dma_half_flag      = false;
        block_pending      = false;
        HAL_TIM_Base_Start(&htim3);
    }

    current_modo = modo;
}

bool task_dsp_is_clipping(void)
{
    return flag_clipping;
}

const espectro_t *task_dsp_get_espectro_ptr(void)
{
    return &espectro_actual;
}

uint32_t task_dsp_get_lost_blocks(void)
{
    return bloques_perdidos;
}

/********************** external functions definition ************************/
void task_dsp_init(void *parameters)
{
    memset(&espectro_actual, 0, sizeof(espectro_actual));
    dma_half_flag      = false;
    block_pending      = false;
    discard_next_block = false;
    flag_clipping      = false;
    sat_block_cnt      = 0u;
    clean_block_cnt    = 0u;
    bloques_perdidos   = 0u;
    current_modo       = DSP_MODO_ANALISIS;

    /* Inicializar LUT de FHT en RAM antes de la primera transformada */
    Twiddle_Init();

    /* Calibrar ADC1 y arrancar DMA circular de 512 muestras + TIM3 */
    HAL_ADCEx_Calibration_Start(&hadc1);
    HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_dma_buffer, DSP_DMA_BUF_LEN);
    HAL_TIM_Base_Start(&htim3);
}

void task_dsp_update(void *parameters)
{
    task_dsp_statechart();
}

/********************** end of file ******************************************/
