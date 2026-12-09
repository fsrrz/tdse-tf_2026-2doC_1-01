/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Adquisicion (TIM3 + ADC1 + DMA) y procesamiento espectral (FHT, magnitudes y bandas).
 */

#ifndef TASK_DSP_H_
#define TASK_DSP_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions ********************************************/
#include <stdint.h>

/********************** macros ************************************************/

/********************** typedef ***********************************************/

/********************** external data declaration *****************************/
extern uint16_t adc_dma_buffer[];

/********************** external functions declaration ************************/
/* Postea EV_SYS_BUF_READY a task_system al tomar un bloque y EV_SYS_DSP_DONE al terminarlo.
 * Lee la ganancia y el perfil desde task_system_dta_list[NORMAL]. */
extern void task_dsp_init(void *parameters);
extern void task_dsp_update(void *parameters);

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_DSP_H_ */

/********************** end of file ******************************************/
