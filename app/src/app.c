#include <stddef.h>
#include <stdint.h>
#include "main.h"
#include "app.h"
#include "task_system.h"
#include "task_sensor.h"
#include "task_dsp.h"
#include "task_matrix.h"
#include "task_lcd.h"
#include "task_bt.h"
#include "task_actuator.h"
#include "app_config.h"
/* Si hadc1 y htim3 no están declarados como extern en main.h, dejalos acá: */
extern ADC_HandleTypeDef hadc1;
extern TIM_HandleTypeDef htim3;

/* Asegurate de que adc_dma_buffer y ADC_BUF_LEN estén declarados en task_dsp.h
 * o en el header que corresponda. */

void app_init(void)
{
    /* Inicialización de tareas (task_system_init carga la Flash) */
    task_system_init(NULL);
    task_sensor_init(NULL);
    task_dsp_init(NULL);
    task_matrix_init(NULL);
    task_lcd_init(NULL);
    task_bt_init(NULL);
    task_actuator_init(NULL);

    }
