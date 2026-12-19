

/********************** inclusions *******************************************/
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "main.h"
#include "app.h"
#include "app_config.h"
#include "task_sensor.h"
#include "task_dsp.h"
#include "task_system.h"
#include "task_matrix.h"
#include "task_lcd.h"
#include "task_bt.h"
#include "task_actuator.h"

/********************** macros and definitions *******************************/
#define CPU_FREQ_MHZ        72ul    /* 72 ciclos = 1 us */

typedef struct {
    void (*task_init)(void *);
    void (*task_update)(void *);
    void *parameters;
} task_cfg_t;

typedef struct {
    uint32_t WCET_us;               /* Worst-Case Execution Time en microsegundos */
} task_dta_t;

/********************** internal data definition *****************************/
/* escrutar procesar actuar */
const task_cfg_t task_cfg_list[] = {
    {task_sensor_init,   task_sensor_update,   NULL},
    {task_dsp_init,      task_dsp_update,      NULL},
    {task_matrix_init,   task_matrix_update,   NULL},
    {task_lcd_init,      task_lcd_update,      NULL},
    {task_bt_init,       task_bt_update,       NULL},
    {task_actuator_init, task_actuator_update, NULL},
    {task_system_init,   task_system_update,   NULL}
};

#define TASK_QTY    (sizeof(task_cfg_list) / sizeof(task_cfg_t))

/* orden de ejecucion en app_update sensor DSP  system actuadores */
static const uint8_t task_run_order[TASK_QTY] = {
    0u, /* task_sensor   */
    1u, /* task_dsp      */
    6u, /* task_system   */
    2u, /* task_matrix   */
    3u, /* task_lcd      */
    4u, /* task_bt       */
    5u  /* task_actuator */
};

task_dta_t task_dta_list[TASK_QTY];

/********************** external data definition *****************************/
volatile uint32_t g_app_tick_cnt = 0ul;
uint32_t g_app_runtime_us = 0ul;    /* Tiempo total del ultimo ciclo (us) */
uint32_t g_app_wcet_us    = 0ul;    /* Peor tiempo total del Super-Loop (us) */

/********************** internal functions definition ************************/
static void dwt_init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0ul;
    DWT->CTRL  |= DWT_CTRL_CYCCNTENA_Msk;
}

/********************** external functions definition ************************/
void app_init(void)
{
    uint32_t index;

    dwt_init();

    /* Inicializa primero todos los perifericos/tareas y al final task_system */
    for (index = 0ul; TASK_QTY > index; index++)
    {
        task_dta_list[index].WCET_us = 0ul;
        task_cfg_list[index].task_init(task_cfg_list[index].parameters);
    }

    __disable_irq();
    g_app_tick_cnt = 0ul;
    __enable_irq();
}

void app_update(void)
{
    uint32_t i;
    uint8_t idx;
    uint32_t cycles_start;
    uint32_t elapsed_us;
    uint32_t total_us;

    /* Solo ejecuta un ciclo de tareas cuando paso al menos 1 ms (SysTick) */
    if (0ul < g_app_tick_cnt)
    {
        __disable_irq();
        g_app_tick_cnt--;
        __enable_irq();

        total_us = 0ul;

        for (i = 0ul; TASK_QTY > i; i++)
        {
            idx = task_run_order[i];

            DWT->CYCCNT  = 0ul;
            cycles_start = DWT->CYCCNT;

            task_cfg_list[idx].task_update(task_cfg_list[idx].parameters);

            elapsed_us = (DWT->CYCCNT - cycles_start) / CPU_FREQ_MHZ;
            total_us  += elapsed_us;

            if (elapsed_us > task_dta_list[idx].WCET_us)
            {
                task_dta_list[idx].WCET_us = elapsed_us;
            }
        }

        g_app_runtime_us = total_us;
        if (total_us > g_app_wcet_us)
        {
            g_app_wcet_us = total_us;
        }
    }

    /* Si no quedaron ticks pendientes, duerme la CPU hasta la proxima IRQ */
    if (0ul == g_app_tick_cnt)
    {
        __WFI();
    }
}

/* Callback llamado cada 1 ms desde SysTick_Handler() */
void HAL_SYSTICK_Callback(void)
{
    g_app_tick_cnt++;
}
