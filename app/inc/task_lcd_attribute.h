/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Atributos, estados, eventos e interfaz de ordenes de task_lcd.
 */

#ifndef TASK_LCD_ATTRIBUTE_H_
#define TASK_LCD_ATTRIBUTE_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions *******************************************/
#include <stdbool.h>
#include <stdint.h>

/********************** macros ***********************************************/
#define LCD_COLS            16u
#define LCD_ROWS            2u

/********************** typedef **********************************************/
/* Pantallas / modos visuales del LCD ordenados por task_system */
typedef enum task_lcd_screen {LCD_MODO_NORMAL,
                              LCD_MODO_SETUP,
                              LCD_MODO_FALLA,
                              LCD_GUARDADO_OK,
                              LCD_SCREEN_QTY,
                             } task_lcd_screen_t;

/* Events to excite Task LCD */
typedef enum task_lcd_ev {EV_LCD_IDLE,
                          EV_LCD_SET_SCREEN,
                          EV_LCD_UPDATE_DATA,
                         } task_lcd_ev_t;

/* States of Task LCD (maquina no bloqueante para HD44780) */
typedef enum task_lcd_st {ST_LCD_INIT,
                          ST_LCD_IDLE,
                          ST_LCD_SET_CURSOR_L1,
                          ST_LCD_WRITE_L1,
                          ST_LCD_SET_CURSOR_L2,
                          ST_LCD_WRITE_L2,
                         } task_lcd_st_t;

typedef struct
{
    uint32_t            tick;
    task_lcd_st_t       state;
    task_lcd_ev_t       event;
    bool                flag;

    /* Pantalla activa y parametros a mostrar */
    task_lcd_screen_t   screen;
    uint16_t            freq_pico_hz;
    uint8_t             ganancia;
    uint8_t             perfil;
    uint8_t             brillo;

    /* Buffers internos de 16 caracteres + '\0' */
    char                line1[LCD_COLS + 1u];
    char                line2[LCD_COLS + 1u];
    uint8_t             char_idx;
} task_lcd_dta_t;

/********************** external data declaration ****************************/
extern task_lcd_dta_t task_lcd_dta;

/********************** external functions declaration ***********************/
extern void put_actuator_lcd(task_lcd_screen_t screen);
extern void put_actuator_lcd_normal_data(uint16_t freq_pico_hz, uint8_t perfil);
extern void put_actuator_lcd_setup_data(uint8_t ganancia, uint8_t perfil, uint8_t brillo);

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_LCD_ATTRIBUTE_H_ */

/********************** end of file ******************************************/
