/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Interfaz de ordenes hacia task_bt.
 */

/********************** inclusions *******************************************/
/* Project includes */
#include "main.h"

/* Application & Tasks includes */
#include "board.h"
#include "app.h"
#include "task_bt_attribute.h"
#include "task_bt.h"

/********************** macros and definitions *******************************/

/********************** internal data declaration ****************************/

/********************** internal functions declaration ***********************/

/********************** internal data definition *****************************/

/********************** external data declaration ****************************/

/********************** external functions definition ************************/
void put_actuator_bt(task_bt_mode_t mode)
{
    if (BT_MODE_QTY <= mode)
    {
        return;
    }

    task_bt_dta.mode  = mode;
    task_bt_dta.event = EV_BT_SET_MODE;
    task_bt_dta.flag  = true;
}

void put_actuator_bt_telemetry(uint16_t freq_pico_hz, const uint8_t bands[BT_BANDS_QTY])
{
    uint8_t i;

    task_bt_dta.freq_pico_hz = freq_pico_hz;

    if (NULL != bands)
    {
        for (i = 0u; BT_BANDS_QTY > i; i++)
        {
            task_bt_dta.bands[i] = bands[i];
        }
    }

    task_bt_dta.event = EV_BT_SEND_TELEMETRY;
    task_bt_dta.flag  = true;
}

/********************** end of file ******************************************/
