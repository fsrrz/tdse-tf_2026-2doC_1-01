/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Controlador no bloqueante para modulo Bluetooth HM-10 (USART1 + DMA).
 */

/********************** inclusions *******************************************/
/* Standard includes */
#include <stdio.h>
#include <string.h>

/* Project includes */
#include "main.h"

/* Application & Tasks includes */
#include "board.h"
#include "app.h"
#include "task_bt_attribute.h"
#include "task_bt.h"

/********************** macros and definitions *******************************/
#define DEL_BT_MIN          0ul

/********************** internal data declaration ****************************/

/********************** internal functions declaration ***********************/
static void bt_format_frame(void);
static void bt_start_dma_tx(void);
static void task_bt_statechart(void);

/********************** internal data definition *****************************/
const char *p_task_bt   = "Task BT (HM-10 UART Statechart)";
const char *p_task_bt_  = "Non-Blocking Code";
const char *p_task_bt__ = "(Update by Time Code, period = 1mS)";

/* Handle de UART generado por CubeMX para USART1 */
extern UART_HandleTypeDef huart1;

/********************** external data declaration ****************************/
task_bt_dta_t task_bt_dta = {
    .tick         = DEL_BT_MIN,
    .state        = ST_BT_IDLE,
    .event        = EV_BT_IDLE,
    .flag         = false,
    .mode         = BT_OFF,
    .freq_pico_hz = 0u,
    .bands        = {0u},
    .tx_buf       = {0},
    .tx_len       = 0u,
    .tx_busy      = false
};

/********************** internal functions definition ************************/
static void bt_format_frame(void)
{
    int len = 0;

    switch (task_bt_dta.mode)
    {
        case BT_TELEMETRIA_ON:
            len = snprintf(task_bt_dta.tx_buf,
                           sizeof(task_bt_dta.tx_buf),
                           "OK,PICO:%u,B:%u,%u,%u,%u,%u,%u,%u,%u\r\n",
                           (unsigned int)task_bt_dta.freq_pico_hz,
                           (unsigned int)task_bt_dta.bands[0],
                           (unsigned int)task_bt_dta.bands[1],
                           (unsigned int)task_bt_dta.bands[2],
                           (unsigned int)task_bt_dta.bands[3],
                           (unsigned int)task_bt_dta.bands[4],
                           (unsigned int)task_bt_dta.bands[5],
                           (unsigned int)task_bt_dta.bands[6],
                           (unsigned int)task_bt_dta.bands[7]);
            break;

        case BT_ALERTA_FALLA:
            len = snprintf(task_bt_dta.tx_buf,
                           sizeof(task_bt_dta.tx_buf),
                           "FALLA,CLIPPING_CRITICO\r\n");
            break;

        case BT_OFF:
        default:
            len = snprintf(task_bt_dta.tx_buf,
                           sizeof(task_bt_dta.tx_buf),
                           "PAUSA,SETUP\r\n");
            break;
    }

    if (0 < len)
    {
        task_bt_dta.tx_len = (BT_TX_BUF_LEN <= (uint16_t)len) ? (BT_TX_BUF_LEN - 1u) : (uint16_t)len;
    }
    else
    {
        task_bt_dta.tx_len = 0u;
    }
}

static void bt_start_dma_tx(void)
{
    if ((true == task_bt_dta.tx_busy) || (0u == task_bt_dta.tx_len))
    {
        return;
    }

    task_bt_dta.tx_busy = true;
    HAL_UART_Transmit_DMA(&huart1,
                          (uint8_t *)task_bt_dta.tx_buf,
                          task_bt_dta.tx_len);
}

/********************** external functions definition ************************/
void task_bt_init(void *parameters)
{
    uint8_t i;

    task_bt_dta.tick         = DEL_BT_MIN;
    task_bt_dta.state        = ST_BT_IDLE;
    task_bt_dta.event        = EV_BT_IDLE;
    task_bt_dta.flag         = false;
    task_bt_dta.mode         = BT_OFF;
    task_bt_dta.freq_pico_hz = 0u;
    task_bt_dta.tx_len       = 0u;
    task_bt_dta.tx_busy      = false;

    for (i = 0u; BT_BANDS_QTY > i; i++)
    {
        task_bt_dta.bands[i] = 0u;
    }
}

void task_bt_update(void *parameters)
{
    task_bt_statechart();
}

void task_bt_tx_cplt_callback(void)
{
    task_bt_dta.tx_busy = false;
}

static void task_bt_statechart(void)
{
    switch (task_bt_dta.state)
    {
        case ST_BT_IDLE:
            if (true == task_bt_dta.flag)
            {
                if ((EV_BT_SET_MODE == task_bt_dta.event) ||
                    ((EV_BT_SEND_TELEMETRY == task_bt_dta.event) &&
                     (BT_TELEMETRIA_ON == task_bt_dta.mode)))
                {
                    if (false == task_bt_dta.tx_busy)
                    {
                        task_bt_dta.flag = false;
                        bt_format_frame();
                        bt_start_dma_tx();
                        task_bt_dta.state = ST_BT_TRANSMITTING;
                    }
                }
                else
                {
                    /* Descarta telemetria si el modo activo es BT_OFF o BT_ALERTA_FALLA */
                    task_bt_dta.flag = false;
                }
            }
            break;

        case ST_BT_TRANSMITTING:
            if (false == task_bt_dta.tx_busy)
            {
                task_bt_dta.state = ST_BT_IDLE;
            }
            break;

        default:
            task_bt_dta.tick  = DEL_BT_MIN;
            task_bt_dta.state = ST_BT_IDLE;
            task_bt_dta.flag  = false;
            break;
    }
}

/********************** end of file ******************************************/
