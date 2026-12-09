/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Atributos, estados, eventos e interfaz de ordenes de task_actuator.
 */

#ifndef TASK_ACTUATOR_ATTRIBUTE_H_
#define TASK_ACTUATOR_ATTRIBUTE_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions *******************************************/
#include <stdbool.h>
#include <stdint.h>

/********************** macros ***********************************************/

/********************** typedef **********************************************/
/* Identifiers of Task Actuator */
typedef enum task_actuator_id {ID_LED_RUN,
                               ID_BUZZER,
                               ACTUATOR_ID_QTY,
                              } task_actuator_id_t;

/* Events to excite Task Actuator */
typedef enum task_actuator_ev {EV_ACT_IDLE,
                               EV_ACT_TURN_ON,
                               EV_ACT_TURN_OFF,
                               EV_ACT_BLINK,
                              } task_actuator_ev_t;

/* States of Task Actuator */
typedef enum task_actuator_st {ST_ACT_OFF,
                               ST_ACT_ON,
                               ST_ACT_BLINK_ON,
                               ST_ACT_BLINK_OFF,
                              } task_actuator_st_t;

typedef struct
{
    uint32_t            tick;
    task_actuator_st_t  state;
    task_actuator_ev_t  event;
    bool                flag;
} task_actuator_dta_t;

/********************** external data declaration ****************************/
extern task_actuator_dta_t task_actuator_dta_list[];

/********************** external functions declaration ***********************/
extern void put_actuator_status_led(uint8_t led_id, bool state);
extern void put_actuator_buzzer(bool state);
extern bool get_actuator_status_led_state(uint8_t led_id);

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_ACTUATOR_ATTRIBUTE_H_ */

/********************** end of file ******************************************/
