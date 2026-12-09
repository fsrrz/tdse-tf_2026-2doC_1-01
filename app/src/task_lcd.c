/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Controlador no bloqueante para display LCD alfanumerico 16x2 (HD44780, 4 bits).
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
#include "task_lcd_attribute.h"
#include "task_lcd.h"

/********************** macros and definitions *******************************/
#define DEL_LCD_MIN             0ul
#define DEL_LCD_PWR_ON          45ul    /* Espera inicial > 40 ms tras Vcc */
#define DEL_LCD_INIT_STEP1      5ul     /* Espera > 4.1 ms */
#define DEL_LCD_INIT_STEP2      2ul     /* Espera > 100 us */

/* Comandos estandar HD44780 */
#define LCD_CMD_4BIT_2LINES     0x28u   /* Modo 4 bits, 2 lineas, matriz 5x8 */
#define LCD_CMD_DISP_ON         0x0Cu   /* Display ON, cursor OFF, blink OFF */
#define LCD_CMD_ENTRY_MODE      0x06u   /* Incremento automatico, sin shift */
#define LCD_CMD_CLEAR           0x01u   /* Borrar pantalla */
#define LCD_CMD_ADDR_LINE1      0x80u   /* DDRAM 0x00 (Fila 1, Col 0) */
#define LCD_CMD_ADDR_LINE2      0xC0u   /* DDRAM 0x40 (Fila 2, Col 0) */

/********************** internal data declaration ****************************/

/********************** internal functions declaration ***********************/
static void lcd_pulse_enable(void);
static void lcd_write_nibble(uint8_t nibble);
static void lcd_send_byte(uint8_t value, bool is_data);
static void lcd_format_buffers(void);
static void task_lcd_statechart(void);

/********************** internal data definition *****************************/
const char *p_task_lcd   = "Task LCD (HD44780 16x2 Statechart)";
const char *p_task_lcd_  = "Non-Blocking Code";
const char *p_task_lcd__ = "(Update by Time Code, period = 1mS)";

static uint8_t init_step = 0u;

/********************** external data declaration ****************************/
task_lcd_dta_t task_lcd_dta = {
    .tick         = DEL_LCD_PWR_ON,
    .state        = ST_LCD_INIT,
    .event        = EV_LCD_IDLE,
    .flag         = false,
    .screen       = LCD_MODO_NORMAL,
    .freq_pico_hz = 0u,
    .ganancia     = 1u,
    .perfil       = 0u,
    .brillo       = 50u,
    .line1        = "                ",
    .line2        = "                ",
    .char_idx     = 0u
};

/********************** internal functions definition ************************/
static void lcd_pulse_enable(void)
{
    /* Pulso Enable >= 450 ns (a 72 MHz, ~40 NOPs equivalen a ~550 ns) */
    HAL_GPIO_WritePin(LCD_E_GPIO_Port, LCD_E_Pin, GPIO_PIN_SET);
    for (volatile uint8_t i = 0u; i < 40u; i++)
    {
        __NOP();
    }
    HAL_GPIO_WritePin(LCD_E_GPIO_Port, LCD_E_Pin, GPIO_PIN_RESET);
}

static void lcd_write_nibble(uint8_t nibble)
{
    HAL_GPIO_WritePin(LCD_D4_GPIO_Port, LCD_D4_Pin, (nibble & 0x01u) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_D5_GPIO_Port, LCD_D5_Pin, (nibble & 0x02u) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_D6_GPIO_Port, LCD_D6_Pin, (nibble & 0x04u) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_D7_GPIO_Port, LCD_D7_Pin, (nibble & 0x08u) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    lcd_pulse_enable();
}

static void lcd_send_byte(uint8_t value, bool is_data)
{
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, is_data ? GPIO_PIN_SET : GPIO_PIN_RESET);
    lcd_write_nibble((value >> 4u) & 0x0Fu);
    lcd_write_nibble(value & 0x0Fu);
}

static void lcd_format_buffers(void)
{
    char raw1[LCD_COLS + 1u];
    char raw2[LCD_COLS + 1u];

    switch (task_lcd_dta.screen)
    {
        case LCD_MODO_NORMAL:
            snprintf(raw1, sizeof(raw1), "NORMAL   PRF:%u", (unsigned int)task_lcd_dta.perfil);
            snprintf(raw2, sizeof(raw2), "Pico: %4u Hz", (unsigned int)task_lcd_dta.freq_pico_hz);
            break;

        case LCD_MODO_SETUP:
            snprintf(raw1, sizeof(raw1), "SET-UP   GAN:%u", (unsigned int)task_lcd_dta.ganancia);
            snprintf(raw2, sizeof(raw2), "PRF:%u   BRI:%3u",
                     (unsigned int)task_lcd_dta.perfil,
                     (unsigned int)task_lcd_dta.brillo);
            break;

        case LCD_MODO_FALLA:
            snprintf(raw1, sizeof(raw1), "! ALERTA FALLA !");
            snprintf(raw2, sizeof(raw2), "SENAL SATURADA");
            break;

        case LCD_GUARDADO_OK:
            snprintf(raw1, sizeof(raw1), "CONFIG GUARDADA");
            snprintf(raw2, sizeof(raw2), "FLASH OK");
            break;

        default:
            snprintf(raw1, sizeof(raw1), "ANALIZADOR AUDIO");
            snprintf(raw2, sizeof(raw2), "INICIANDO...");
            break;
    }

    /* Rellenar con espacios hasta completar exactamente 16 columnas */
    snprintf(task_lcd_dta.line1, sizeof(task_lcd_dta.line1), "%-16.16s", raw1);
    snprintf(task_lcd_dta.line2, sizeof(task_lcd_dta.line2), "%-16.16s", raw2);
}

/********************** external functions definition ************************/
void task_lcd_init(void *parameters)
{
    init_step             = 0u;
    task_lcd_dta.tick     = DEL_LCD_PWR_ON;
    task_lcd_dta.state    = ST_LCD_INIT;
    task_lcd_dta.event    = EV_LCD_IDLE;
    task_lcd_dta.flag     = false;
    task_lcd_dta.char_idx = 0u;

    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_E_GPIO_Port,  LCD_E_Pin,  GPIO_PIN_RESET);
}

void task_lcd_update(void *parameters)
{
    task_lcd_statechart();
}

static void task_lcd_statechart(void)
{
    switch (task_lcd_dta.state)
    {
        case ST_LCD_INIT:
            if (DEL_LCD_MIN < task_lcd_dta.tick)
            {
                task_lcd_dta.tick--;
                break;
            }

            /* Secuencia oficial de inicializacion HD44780 en 4 bits sin delays bloqueantes */
            switch (init_step)
            {
                case 0u:
                    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_RESET);
                    lcd_write_nibble(0x03u);
                    task_lcd_dta.tick = DEL_LCD_INIT_STEP1;
                    init_step++;
                    break;

                case 1u:
                    lcd_write_nibble(0x03u);
                    task_lcd_dta.tick = DEL_LCD_INIT_STEP2;
                    init_step++;
                    break;

                case 2u:
                    lcd_write_nibble(0x03u);
                    task_lcd_dta.tick = DEL_LCD_INIT_STEP2;
                    init_step++;
                    break;

                case 3u:
                    lcd_write_nibble(0x02u);    /* Pasa a interfaz de 4 bits */
                    task_lcd_dta.tick = DEL_LCD_INIT_STEP2;
                    init_step++;
                    break;

                case 4u:
                    lcd_send_byte(LCD_CMD_4BIT_2LINES, false);
                    task_lcd_dta.tick = DEL_LCD_INIT_STEP2;
                    init_step++;
                    break;

                case 5u:
                    lcd_send_byte(LCD_CMD_DISP_ON, false);
                    task_lcd_dta.tick = DEL_LCD_INIT_STEP2;
                    init_step++;
                    break;

                case 6u:
                    lcd_send_byte(LCD_CMD_ENTRY_MODE, false);
                    task_lcd_dta.tick = DEL_LCD_INIT_STEP2;
                    init_step++;
                    break;

                case 7u:
                    lcd_send_byte(LCD_CMD_CLEAR, false);
                    task_lcd_dta.tick = DEL_LCD_INIT_STEP2;
                    init_step++;
                    break;

                default:
                    lcd_format_buffers();
                    task_lcd_dta.state = ST_LCD_SET_CURSOR_L1;
                    break;
            }
            break;

        case ST_LCD_IDLE:
            if (true == task_lcd_dta.flag)
            {
                task_lcd_dta.flag = false;

                if ((EV_LCD_SET_SCREEN == task_lcd_dta.event) ||
                    (EV_LCD_UPDATE_DATA == task_lcd_dta.event))
                {
                    lcd_format_buffers();
                    task_lcd_dta.state = ST_LCD_SET_CURSOR_L1;
                }
            }
            break;

        case ST_LCD_SET_CURSOR_L1:
            lcd_send_byte(LCD_CMD_ADDR_LINE1, false);
            task_lcd_dta.char_idx = 0u;
            task_lcd_dta.state    = ST_LCD_WRITE_L1;
            break;

        case ST_LCD_WRITE_L1:
            if (LCD_COLS > task_lcd_dta.char_idx)
            {
                lcd_send_byte((uint8_t)task_lcd_dta.line1[task_lcd_dta.char_idx], true);
                task_lcd_dta.char_idx++;
            }
            else
            {
                task_lcd_dta.state = ST_LCD_SET_CURSOR_L2;
            }
            break;

        case ST_LCD_SET_CURSOR_L2:
            lcd_send_byte(LCD_CMD_ADDR_LINE2, false);
            task_lcd_dta.char_idx = 0u;
            task_lcd_dta.state    = ST_LCD_WRITE_L2;
            break;

        case ST_LCD_WRITE_L2:
            if (LCD_COLS > task_lcd_dta.char_idx)
            {
                lcd_send_byte((uint8_t)task_lcd_dta.line2[task_lcd_dta.char_idx], true);
                task_lcd_dta.char_idx++;
            }
            else
            {
                task_lcd_dta.state = ST_LCD_IDLE;
            }
            break;

        default:
            task_lcd_dta.tick     = DEL_LCD_MIN;
            task_lcd_dta.state    = ST_LCD_IDLE;
            task_lcd_dta.flag     = false;
            task_lcd_dta.char_idx = 0u;
            break;
    }
}

/********************** end of file ******************************************/
