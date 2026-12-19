/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Interfaz de control y resultados de task_dsp.
 */

/********************** inclusions *******************************************/
#include "main.h"
#include "board.h"
#include "app.h"
#include "task_dsp_attribute.h"
#include "task_dsp.h"

/********************** external functions declaration ***********************/
/* Hooks internos implementados en task_dsp.c */
extern void task_dsp_set_isr_half(uint8_t mitad);
extern void task_dsp_set_modo_interno(task_dsp_modo_t modo);
extern bool task_dsp_is_clipping(void);
extern const espectro_t *task_dsp_get_espectro_ptr(void);
extern uint32_t task_dsp_get_lost_blocks(void);

/********************** external functions definition ************************/
void isr_dsp_buf_ready(uint8_t mitad)
{
    task_dsp_set_isr_half(mitad);
}

void put_dsp_modo(task_dsp_modo_t modo)
{
    task_dsp_set_modo_interno(modo);
}

bool get_dsp_clipping(void)
{
    return task_dsp_is_clipping();
}

const espectro_t *get_dsp_espectro(void)
{
    return task_dsp_get_espectro_ptr();
}

uint32_t get_dsp_bloques_perdidos(void)
{
    return task_dsp_get_lost_blocks();
}

/********************** end of file ******************************************/
