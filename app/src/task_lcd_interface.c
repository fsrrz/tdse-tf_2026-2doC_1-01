/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Interfaz de ordenes hacia task_lcd.
 */

/********************** inclusions *******************************************/
/* Project includes */
#include "main.h"

/* Application & Tasks includes */
#include "board.h"
#include "app.h"
#include "task_lcd_attribute.h"
#include "task_lcd.h"

/********************** macros and definitions *******************************/

/********************** internal data declaration ****************************/

/********************** internal functions declaration ***********************/

/********************** internal data definition *****************************/

/********************** external data declaration ****************************/

/********************** external functions definition ************************/
void put_actuator_lcd(task_lcd_screen_t screen)
{
    if (LCD_SCREEN_QTY <= screen)
    {
        return;
    }

    task_lcd_dta.screen = screen;
    task_lcd_dta.event  = EV_LCD_SET_SCREEN;
    task_lcd_dta.flag   = true;
}

void put_actuator_lcd_normal_data(uint16_t freq_pico_hz, uint8_t perfil)
{
    task_lcd_dta.freq_pico_hz = freq_pico_hz;
    task_lcd_dta.perfil       = perfil;
    task_lcd_dta.event        = EV_LCD_UPDATE_DATA;
    task_lcd_dta.flag         = true;
}

void put_actuator_lcd_setup_data(uint8_t ganancia, uint8_t perfil, uint8_t brillo)
{
    task_lcd_dta.ganancia = ganancia;
    task_lcd_dta.perfil   = perfil;
    task_lcd_dta.brillo   = brillo;
    task_lcd_dta.event    = EV_LCD_UPDATE_DATA;
    task_lcd_dta.flag     = true;
}

/********************** end of file ******************************************/
