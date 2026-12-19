/*
 * Copyright (c) 2026 Juan Manuel Cruz <jcruz@fi.uba.ar> <jcruz@frba.utn.edu.ar>.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived from
 *    this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
 * STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
 * IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 * @author : Juan Manuel Cruz <jcruz@fi.uba.ar> <jcruz@frba.utn.edu.ar>
 */

/********************** inclusions *******************************************/
/* Project includes */
#include "main.h"

/* Application & Tasks includes */
#include "board.h"
#include "app.h"
#include "storage.h"
#include "task_actuator_attribute.h"
#include "task_system_attribute.h"
#include "task_system.h"
#include "task_system_interface.h"
#include "task_dsp.h"
#include "task_dsp_attribute.h"
#include "task_matrix.h"
#include "task_matrix_attribute.h"
#include "task_lcd.h"
#include "task_lcd_attribute.h"
#include "task_bt.h"
#include "task_bt_attribute.h"

/********************** macros and definitions *******************************/
#define DEL_SYS_MIN         0ul
#define DEL_SYS_MED         250ul
#define DEL_SYS_MAX         500ul

/* Modes to excite Task System */
typedef enum task_system_mode {NORMAL, SETUP, FALLA, MODE_QTY} task_system_mode_t;
#define SYSTEM_DTA_QTY      MODE_QTY

/********************** internal functions declaration ***********************/
void task_system_normal_statechart(void);
void task_system_setup_statechart(void);
void task_system_falla_statechart(void);

void task_system_set_mode(task_system_mode_t);

/********************** internal data definition *****************************/
const char *p_task_system   = "Task System (System Statechart)";
const char *p_task_system_  = "Non-Blocking Code";
const char *p_task_system__ = "(Update by Time Code, period = 1mS)";

/********************** external data declaration ****************************/
task_system_mode_t g_task_system_mode;
task_system_dta_t task_system_dta_list[SYSTEM_DTA_QTY];
/********************** external functions definition ************************/
void task_system_init(void *parameters)
{
    uint32_t index;
    uint8_t init_ganancia, init_perfil, init_brillo;
    task_system_dta_t *p_task_system_dta;

    init_event_task_system();

    /* 1. Leer configuracion persistente desde Flash */
    cargar_flash(&init_ganancia, &init_perfil, &init_brillo);

    for (index = 0; SYSTEM_DTA_QTY > index; index++)
    {
        p_task_system_dta = &task_system_dta_list[index];
        p_task_system_dta->event    = EV_SYS_IDLE;
        p_task_system_dta->flag     = false;
        p_task_system_dta->ganancia = init_ganancia;
        p_task_system_dta->perfil   = init_perfil;
        p_task_system_dta->brillo   = init_brillo;
    }

    /* Aplicar configuracion inicial a la matriz LED */
    task_matrix_set_config(init_perfil, init_brillo);

    /* 2. Estado inicial propio de cada sub-statechart */
    task_system_dta_list[NORMAL].state = ST_SYS_ADQUISICION_ACTIVA;
    task_system_dta_list[SETUP].state  = ST_SYS_EDITAR_PARAMETROS;
    task_system_dta_list[FALLA].state  = ST_SYS_ALERTA_SATURACION;

    /* 3. Evaluar posicion inicial del DIP_SW0 para elegir modo de arranque */
    if (DIP_ON == HAL_GPIO_ReadPin(DIP_SW0_PORT, DIP_SW0_PIN))
    {
        put_dsp_modo(DSP_MODO_PAUSA);
        put_actuator_status_led(ID_LED_RUN, false);
        put_actuator_matrix(MATRIX_OFF);
        put_actuator_lcd(LCD_MODO_SETUP);
        put_actuator_lcd_setup_data(init_ganancia, init_perfil, init_brillo);
        put_actuator_bt(BT_OFF);
        task_system_set_mode(SETUP);
    }
    else
    {
        put_dsp_modo(DSP_MODO_ANALISIS);
        put_actuator_status_led(ID_LED_RUN, true);
        put_actuator_matrix(MATRIX_ESPECTRO);
        put_actuator_lcd(LCD_MODO_NORMAL);
        put_actuator_bt(BT_TELEMETRIA_ON);
        task_system_set_mode(NORMAL);
    }
}

void task_system_update(void *parameters)
{
    /* Run Task Statechart */
    switch (g_task_system_mode)
    {
        case NORMAL:
            task_system_normal_statechart();
            break;

        case SETUP:
            task_system_setup_statechart();
            break;

        case FALLA:
            task_system_falla_statechart();
            break;

        default:
            task_system_set_mode(NORMAL);
            break;
    }
}

void task_system_normal_statechart(void)
{
    task_system_dta_t *p_task_system_dta;

    p_task_system_dta = &task_system_dta_list[NORMAL];

    if (true == any_event_task_system())
    {
        p_task_system_dta->flag  = true;
        p_task_system_dta->event = get_event_task_system();
    }

    /* 1. Transiciones globales que sacan al sistema de MODO_NORMAL */
    if (true == p_task_system_dta->flag)
    {
        if (EV_SYS_CLIPPING_CRITICO == p_task_system_dta->event)
        {
            p_task_system_dta->flag = false;

            /* Acciones de salida de NORMAL y entrada a FALLA */
            put_dsp_modo(DSP_MODO_MONITOREO);
            put_actuator_status_led(ID_LED_RUN, false);
            put_actuator_buzzer(true);
            put_actuator_matrix(MATRIX_OFF);
            put_actuator_lcd(LCD_MODO_FALLA);
            put_actuator_bt(BT_ALERTA_FALLA);

            /* Deja listos los estados internos para cuando vuelva o entre a FALLA */
            p_task_system_dta->state = ST_SYS_ADQUISICION_ACTIVA;
            task_system_dta_list[FALLA].state = ST_SYS_ALERTA_SATURACION;

            /* Cambia el macroestado activo */
            task_system_set_mode(FALLA);
            return;
        }

        if (EV_SYS_DP0_PRESSED == p_task_system_dta->event)
        {
            p_task_system_dta->flag = false;

            /* Pausar adquisicion y preparar pantalla de configuracion */
            put_dsp_modo(DSP_MODO_PAUSA);
            put_actuator_status_led(ID_LED_RUN, false);
            put_actuator_matrix(MATRIX_OFF);
            put_actuator_lcd(LCD_MODO_SETUP);
            put_actuator_lcd_setup_data(p_task_system_dta->ganancia,
                                        p_task_system_dta->perfil,
                                        p_task_system_dta->brillo);
            put_actuator_bt(BT_OFF);

            p_task_system_dta->state = ST_SYS_ADQUISICION_ACTIVA;
            task_system_dta_list[SETUP].state = ST_SYS_EDITAR_PARAMETROS;

            task_system_set_mode(SETUP);
            return;
        }
    }

    /* 2. Sub-maquina interna de MODO_NORMAL */
    switch (p_task_system_dta->state)
    {
        case ST_SYS_ADQUISICION_ACTIVA:
            if ((true == p_task_system_dta->flag) && (EV_SYS_BUF_READY == p_task_system_dta->event))
            {
                put_dsp_modo(DSP_MODO_ANALISIS);
                p_task_system_dta->state = ST_SYS_PROCESAR_FHT;
                p_task_system_dta->flag  = false;
            }
            break;

        case ST_SYS_PROCESAR_FHT:
            if ((true == p_task_system_dta->flag) && (EV_SYS_DSP_DONE == p_task_system_dta->event))
            {
                put_actuator_matrix(MATRIX_ESPECTRO);
                put_actuator_lcd(LCD_MODO_NORMAL);
                put_actuator_bt(BT_TELEMETRIA_ON);

                p_task_system_dta->state = ST_SYS_ACTUALIZAR_SALIDAS;
                p_task_system_dta->flag  = false;
            }
            break;

        case ST_SYS_ACTUALIZAR_SALIDAS:
            p_task_system_dta->state = ST_SYS_ADQUISICION_ACTIVA;
            break;

        default:
            p_task_system_dta->state = ST_SYS_ADQUISICION_ACTIVA;
            p_task_system_dta->flag  = false;
            break;
    }
}

void task_system_setup_statechart(void)
{
    task_system_dta_t *p_task_system_dta;
    storage_cfg_t cfg;

    /* Update Task System Data Pointer */
    p_task_system_dta = &task_system_dta_list[SETUP];

    if (true == any_event_task_system())
    {
        p_task_system_dta->flag  = true;
        p_task_system_dta->event = get_event_task_system();
    }

    /* 1. Transicion global: salir de SETUP hacia NORMAL al soltar DIP_SW0 */
    if ((true == p_task_system_dta->flag) && (EV_SYS_DP0_NOT_PRESSED == p_task_system_dta->event))
    {
        p_task_system_dta->flag = false;

        /* Propagar parametros editados a NORMAL y a la matriz LED */
        task_system_dta_list[NORMAL].ganancia = p_task_system_dta->ganancia;
        task_system_dta_list[NORMAL].perfil   = p_task_system_dta->perfil;
        task_system_dta_list[NORMAL].brillo   = p_task_system_dta->brillo;
        task_matrix_set_config(p_task_system_dta->perfil, p_task_system_dta->brillo);

        /* Acciones de salida de SETUP y entrada a NORMAL */
        put_dsp_modo(DSP_MODO_ANALISIS);
        put_actuator_status_led(ID_LED_RUN, true);
        put_actuator_buzzer(false);
        put_actuator_matrix(MATRIX_ESPECTRO);
        put_actuator_lcd(LCD_MODO_NORMAL);
        put_actuator_bt(BT_TELEMETRIA_ON);

        /* Reiniciar estados internos */
        p_task_system_dta->state = ST_SYS_EDITAR_PARAMETROS;
        task_system_dta_list[NORMAL].state = ST_SYS_ADQUISICION_ACTIVA;

        task_system_set_mode(NORMAL);
        return;
    }

    /* 2. Sub-maquina interna de MODO_SETUP */
    switch (p_task_system_dta->state)
    {
        case ST_SYS_EDITAR_PARAMETROS:
            if (true == p_task_system_dta->flag)
            {
                p_task_system_dta->flag = false;

                if (EV_SYS_DP1_PRESSED == p_task_system_dta->event)
                {
                    p_task_system_dta->ganancia = (p_task_system_dta->ganancia + 10u) % 110u;
                    put_actuator_lcd_setup_data(p_task_system_dta->ganancia,
                                                p_task_system_dta->perfil,
                                                p_task_system_dta->brillo);
                }
                else if (EV_SYS_DP2_PRESSED == p_task_system_dta->event)
                {
                    p_task_system_dta->perfil = (p_task_system_dta->perfil + 1u) % 3u;
                    put_actuator_lcd_setup_data(p_task_system_dta->ganancia,
                                                p_task_system_dta->perfil,
                                                p_task_system_dta->brillo);
                }
                else if (EV_SYS_BTN_OK_PRESSED == p_task_system_dta->event)
                {
                    /* Asegurar TIM3/ADC1 en pausa antes de borrar y escribir la Flash */
                    put_dsp_modo(DSP_MODO_PAUSA);
                    p_task_system_dta->state = ST_SYS_GUARDAR_FLASH;
                }
            }
            break;

        case ST_SYS_GUARDAR_FLASH:
            /* Guardar configuracion en Flash */
            cfg.ganancia = p_task_system_dta->ganancia;
            cfg.perfil   = p_task_system_dta->perfil;
            cfg.brillo   = p_task_system_dta->brillo;

            if (true == storage_save(&cfg))
            {
                put_actuator_lcd(LCD_GUARDADO_OK);
            }

            p_task_system_dta->state = ST_SYS_EDITAR_PARAMETROS;
            break;

        default:
            p_task_system_dta->tick  = DEL_SYS_MIN;
            p_task_system_dta->state = ST_SYS_EDITAR_PARAMETROS;
            p_task_system_dta->flag  = false;
            break;
    }
}

void task_system_falla_statechart(void)
{
    task_system_dta_t *p_task_system_dta;

    /* Update Task System Data Pointer */
    p_task_system_dta = &task_system_dta_list[FALLA];

    if (true == any_event_task_system())
    {
        p_task_system_dta->flag  = true;
        p_task_system_dta->event = get_event_task_system();
    }

    /* 1. Transiciones globales que sacan al sistema de MODO_FALLA */
    if (true == p_task_system_dta->flag)
    {
        /* Retorno automatico a NORMAL cuando la senal deja de saturar */
        if (EV_SYS_SENAL_EN_RANGO == p_task_system_dta->event)
        {
            p_task_system_dta->flag = false;

            /* Acciones de salida de FALLA y entrada a NORMAL */
            put_dsp_modo(DSP_MODO_ANALISIS);
            put_actuator_buzzer(false);
            put_actuator_status_led(ID_LED_RUN, true);
            put_actuator_matrix(MATRIX_ESPECTRO);
            put_actuator_lcd(LCD_MODO_NORMAL);
            put_actuator_bt(BT_TELEMETRIA_ON);

            p_task_system_dta->state = ST_SYS_ALERTA_SATURACION;
            task_system_dta_list[NORMAL].state = ST_SYS_ADQUISICION_ACTIVA;

            task_system_set_mode(NORMAL);
            return;
        }

        /* Flujo alternativo: pasar a SETUP si el usuario activa DIP_SW0 durante la falla */
        if (EV_SYS_DP0_PRESSED == p_task_system_dta->event)
        {
            p_task_system_dta->flag = false;

            /* Acciones de salida de FALLA y entrada a SETUP */
            put_dsp_modo(DSP_MODO_PAUSA);
            put_actuator_buzzer(false);
            put_actuator_status_led(ID_LED_RUN, false);
            put_actuator_matrix(MATRIX_OFF);
            put_actuator_lcd(LCD_MODO_SETUP);
            put_actuator_lcd_setup_data(p_task_system_dta->ganancia,
                                        p_task_system_dta->perfil,
                                        p_task_system_dta->brillo);
            put_actuator_bt(BT_OFF);

            p_task_system_dta->state = ST_SYS_ALERTA_SATURACION;
            task_system_dta_list[SETUP].state = ST_SYS_EDITAR_PARAMETROS;

            task_system_set_mode(SETUP);
            return;
        }
    }

    /* 2. Sub-maquina interna de MODO_FALLA */
    switch (p_task_system_dta->state)
    {
        case ST_SYS_ALERTA_SATURACION:
            /* Mantiene el monitoreo de nivel de entrada mientras suenan/muestran las alertas */
            if ((true == p_task_system_dta->flag) && (EV_SYS_BUF_READY == p_task_system_dta->event))
            {
                p_task_system_dta->flag = false;
                put_dsp_modo(DSP_MODO_MONITOREO);
            }
            break;

        default:
            p_task_system_dta->tick  = DEL_SYS_MIN;
            p_task_system_dta->state = ST_SYS_ALERTA_SATURACION;
            p_task_system_dta->flag  = false;
            break;
    }
}

void task_system_set_mode(task_system_mode_t task_system_mode)
{
    g_task_system_mode = task_system_mode;
}

/********************** end of file ******************************************/
