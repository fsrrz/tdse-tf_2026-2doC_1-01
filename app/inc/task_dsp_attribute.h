/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Atributos, modos e interfaz de control y resultados de task_dsp.
 */

#ifndef TASK_DSP_ATTRIBUTE_H_
#define TASK_DSP_ATTRIBUTE_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions ********************************************/
#include <stdint.h>
#include <stdbool.h>
#include "app_types.h"

/********************** macros ************************************************/

/********************** typedef ***********************************************/
typedef enum
{
    DSP_MODO_PAUSA,       /* TIM3 detenido (pausar_tim3_adc del statechart) */
    DSP_MODO_ANALISIS,    /* NORMAL: vigila saturacion, FHT y bandas */
    DSP_MODO_MONITOREO    /* FALLA: solo vigila saturacion, sin FHT */
} task_dsp_modo_t;

/********************** external data declaration *****************************/

/********************** external functions declaration ************************/
/* Desde app_callbacks.c (contexto ISR). Solo levanta un flag.
 * mitad = 0 en HAL_ADC_ConvHalfCpltCallback, 1 en HAL_ADC_ConvCpltCallback. */
extern void isr_dsp_buf_ready(uint8_t mitad);

/* Ordenes de task_system. Al volver de PAUSA se descarta el primer bloque. */
extern void put_dsp_modo(task_dsp_modo_t modo);

/* flag_clipping del statechart. Con histeresis: se activa tras varios bloques
 * saturados y se libera tras varios limpios, para que el retorno automatico a
 * NORMAL no haga titilar el buzzer. */
extern bool get_dsp_clipping(void);

/* Valido hasta el proximo EV_SYS_DSP_DONE: copiar lo que se necesite. */
extern const espectro_t *get_dsp_espectro(void);

/* Bloques que llegaron sin haber terminado el anterior. */
extern uint32_t get_dsp_bloques_perdidos(void);

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_DSP_ATTRIBUTE_H_ */

/********************** end of file ******************************************/
