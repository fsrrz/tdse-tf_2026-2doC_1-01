/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Callbacks de interrupciones HAL (ADC/DMA, TIM/DMA, UART/DMA).
 */

/********************** inclusions *******************************************/
/* Project includes */
#include "main.h"

/* Application & Tasks includes */
#include "board.h"
#include "app.h"
#include "task_dsp_attribute.h"
#include "task_dsp.h"
#include "task_matrix_attribute.h"
#include "task_bt_attribute.h"

/********************** macros and definitions *******************************/

/********************** internal data declaration ****************************/

/********************** internal functions declaration ***********************/

/********************** internal data definition *****************************/
const char *p_app_callbacks   = "App Callbacks (HAL IRQ -> Task Interfaces)";
const char *p_app_callbacks_  = "Non-Blocking Code";

/********************** external data declaration ****************************/

/********************** external functions definition ************************/
/*
 * 1. ADC1 por DMA Circular (Ping-Pong Buffer de 512 muestras = 2 bloques de 256)
 *    - HalfCplt: la primera mitad del buffer [0..255] esta lista para procesar (mitad = 0).
 *    - ConvCplt: la segunda mitad del buffer [256..511] esta lista para procesar (mitad = 1).
 */
void HAL_ADC_ConvHalfCpltCallback(ADC_HandleTypeDef *hadc)
{
    if (ADC1 == hadc->Instance)
    {
        isr_dsp_buf_ready(0u);
    }
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
    if (ADC1 == hadc->Instance)
    {
        isr_dsp_buf_ready(1u);
    }
}

/*
 * 2. TIM1_CH1 por DMA Normal (Matriz LED RGB 8x8 WS2812B)
 *    - Avisa a task_matrix que termino de enviarse la trama PWM + pulso de reset.
 */
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
    if (TIM1 == htim->Instance)
    {
        task_matrix_dma_cplt_callback();
    }
}

/*
 * 3. USART1 por DMA Normal (Modulo Bluetooth HM-10)
 *    - Libera el flag tx_busy de task_bt al terminar la transmision serie.
 */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    if (USART1 == huart->Instance)
    {
        task_bt_tx_cplt_callback();
    }
}

/********************** end of file ******************************************/
