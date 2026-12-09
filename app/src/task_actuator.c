/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Indicadores locales: LED RUN (LD2) y buzzer, sin bloqueos.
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
#define DEL_ACT_MIN         0ul
#define DEL_ACT_BLINK       250ul

/********************** internal data declaration ****************************/
typedef struct
{
    task_actuator_id_t  identifier;
    GPIO_TypeDef *      gpio_port;
    uint16_t            pin;
    GPIO_PinState       on_state;
    GPIO_PinState       off_state;
} task_actuator_cfg_t;

/********************** internal functions declaration ***********************/
void task_actuator_statechart(void);

/********************** internal data definition *****************************/
const char *p_task_actuator   = "Task Actuator (Actuator Statechart)";
const char *p_task_actuator_  = "Non-Blocking Code";
const char *p_task_actuator__ = "(Update by Time Code, period = 1mS)";

/* Mapeo fisico de pines (ajustar nombres de macros si difieren en board.h) */
const task_actuator_cfg_t task_actuator_cfg_list[] = {
    {ID_LED_RUN, LD2_GPIO_Port,    LD2_Pin,    GPIO_PIN_SET, GPIO_PIN_RESET},
	{ID_BUZZER,  BUZZER_PORT, BUZZER_PIN, GPIO_PIN_SET, GPIO_PIN_RESET}
};

#define ACTUATOR_CFG_QTY    (sizeof(task_actuator_cfg_list) / sizeof(task_actuator_cfg_t))

/********************** external data declaration ****************************/
task_actuator_dta_t task_actuator_dta_list[] = {
    {DEL_ACT_MIN, ST_ACT_OFF, EV_ACT_IDLE, false},
    {DEL_ACT_MIN, ST_ACT_OFF, EV_ACT_IDLE, false}
};

#define ACTUATOR_DTA_QTY    (sizeof(task_actuator_dta_list) / sizeof(task_actuator_dta_t))

/********************** external functions definition ************************/
void task_actuator_init(void *parameters)
{
    uint32_t index;
    task_actuator_dta_t *p_task_actuator_dta;
    const task_actuator_cfg_t *p_task_actuator_cfg;

    for (index = 0; ACTUATOR_DTA_QTY > index; index++)
    {
        p_task_actuator_cfg = &task_actuator_cfg_list[index];
        p_task_actuator_dta = &task_actuator_dta_list[index];

        p_task_actuator_dta->tick  = DEL_ACT_MIN;
        p_task_actuator_dta->state = ST_ACT_OFF;
        p_task_actuator_dta->event = EV_ACT_IDLE;
        p_task_actuator_dta->flag  = false;

        HAL_GPIO_WritePin(p_task_actuator_cfg->gpio_port,
                          p_task_actuator_cfg->pin,
                          p_task_actuator_cfg->off_state);
    }
}

void task_actuator_update(void *parameters)
{
    task_actuator_statechart();
}

void task_actuator_statechart(void)
{
    uint32_t index;
    task_actuator_dta_t *p_task_actuator_dta;
    const task_actuator_cfg_t *p_task_actuator_cfg;

    for (index = 0; ACTUATOR_DTA_QTY > index; index++)
    {
        p_task_actuator_cfg = &task_actuator_cfg_list[index];
        p_task_actuator_dta = &task_actuator_dta_list[index];

        switch (p_task_actuator_dta->state)
        {
            case ST_ACT_OFF:
                if (true == p_task_actuator_dta->flag)
                {
                    p_task_actuator_dta->flag = false;

                    if (EV_ACT_TURN_ON == p_task_actuator_dta->event)
                    {
                        HAL_GPIO_WritePin(p_task_actuator_cfg->gpio_port,
                                          p_task_actuator_cfg->pin,
                                          p_task_actuator_cfg->on_state);
                        p_task_actuator_dta->state = ST_ACT_ON;
                    }
                    else if (EV_ACT_BLINK == p_task_actuator_dta->event)
                    {
                        HAL_GPIO_WritePin(p_task_actuator_cfg->gpio_port,
                                          p_task_actuator_cfg->pin,
                                          p_task_actuator_cfg->on_state);
                        p_task_actuator_dta->tick  = DEL_ACT_BLINK;
                        p_task_actuator_dta->state = ST_ACT_BLINK_ON;
                    }
                }
                break;

            case ST_ACT_ON:
                if (true == p_task_actuator_dta->flag)
                {
                    p_task_actuator_dta->flag = false;

                    if (EV_ACT_TURN_OFF == p_task_actuator_dta->event)
                    {
                        HAL_GPIO_WritePin(p_task_actuator_cfg->gpio_port,
                                          p_task_actuator_cfg->pin,
                                          p_task_actuator_cfg->off_state);
                        p_task_actuator_dta->state = ST_ACT_OFF;
                    }
                    else if (EV_ACT_BLINK == p_task_actuator_dta->event)
                    {
                        HAL_GPIO_WritePin(p_task_actuator_cfg->gpio_port,
                                          p_task_actuator_cfg->pin,
                                          p_task_actuator_cfg->on_state);
                        p_task_actuator_dta->tick  = DEL_ACT_BLINK;
                        p_task_actuator_dta->state = ST_ACT_BLINK_ON;
                    }
                }
                break;

            case ST_ACT_BLINK_ON:
                if ((true == p_task_actuator_dta->flag) && (EV_ACT_TURN_OFF == p_task_actuator_dta->event))
                {
                    p_task_actuator_dta->flag = false;
                    HAL_GPIO_WritePin(p_task_actuator_cfg->gpio_port,
                                      p_task_actuator_cfg->pin,
                                      p_task_actuator_cfg->off_state);
                    p_task_actuator_dta->state = ST_ACT_OFF;
                }
                else if (DEL_ACT_MIN < p_task_actuator_dta->tick)
                {
                    p_task_actuator_dta->tick--;
                }
                else
                {
                    HAL_GPIO_WritePin(p_task_actuator_cfg->gpio_port,
                                      p_task_actuator_cfg->pin,
                                      p_task_actuator_cfg->off_state);
                    p_task_actuator_dta->tick  = DEL_ACT_BLINK;
                    p_task_actuator_dta->state = ST_ACT_BLINK_OFF;
                }
                break;

            case ST_ACT_BLINK_OFF:
                if ((true == p_task_actuator_dta->flag) && (EV_ACT_TURN_OFF == p_task_actuator_dta->event))
                {
                    p_task_actuator_dta->flag = false;
                    p_task_actuator_dta->state = ST_ACT_OFF;
                }
                else if (DEL_ACT_MIN < p_task_actuator_dta->tick)
                {
                    p_task_actuator_dta->tick--;
                }
                else
                {
                    HAL_GPIO_WritePin(p_task_actuator_cfg->gpio_port,
                                      p_task_actuator_cfg->pin,
                                      p_task_actuator_cfg->on_state);
                    p_task_actuator_dta->tick  = DEL_ACT_BLINK;
                    p_task_actuator_dta->state = ST_ACT_BLINK_ON;
                }
                break;

            default:
                p_task_actuator_dta->tick  = DEL_ACT_MIN;
                p_task_actuator_dta->state = ST_ACT_OFF;
                p_task_actuator_dta->event = EV_ACT_IDLE;
                p_task_actuator_dta->flag  = false;
                break;
        }
    }
}

/********************** end of file ******************************************/
