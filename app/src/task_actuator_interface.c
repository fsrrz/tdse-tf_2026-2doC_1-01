/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Interfaz de ordenes hacia task_actuator.
 */

/********************** inclusions *******************************************/
/* Project includes */
#include "main.h"

/* Application & Tasks includes */
#include "board.h"
#include "app.h"
#include "task_actuator_attribute.h"
#include "task_actuator.h"

/********************** macros and definitions *******************************/

/********************** internal data declaration ****************************/

/********************** internal functions declaration ***********************/

/********************** internal data definition *****************************/

/********************** external data declaration ****************************/

/********************** external functions definition ************************/
void put_actuator_status_led(uint8_t led_id, bool state)
{
    if (ACTUATOR_ID_QTY <= led_id)
    {
        return;
    }

    task_actuator_dta_list[led_id].event = (true == state) ? EV_ACT_TURN_ON : EV_ACT_TURN_OFF;
    task_actuator_dta_list[led_id].flag  = true;
}

void put_actuator_buzzer(bool state)
{
    task_actuator_dta_list[ID_BUZZER].event = (true == state) ? EV_ACT_TURN_ON : EV_ACT_TURN_OFF;
    task_actuator_dta_list[ID_BUZZER].flag  = true;
}

bool get_actuator_status_led_state(uint8_t led_id)
{
    if (ACTUATOR_ID_QTY <= led_id)
    {
        return false;
    }

    return ((ST_ACT_ON == task_actuator_dta_list[led_id].state) ||
            (ST_ACT_BLINK_ON == task_actuator_dta_list[led_id].state));
}

/********************** end of file ******************************************/
