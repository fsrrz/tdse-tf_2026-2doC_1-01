/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Controlador no bloqueante para display LCD alfanumerico 16x2 (HD44780).
 */

#ifndef TASK_LCD_H_
#define TASK_LCD_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions ********************************************/

/********************** macros ************************************************/

/********************** typedef ***********************************************/

/********************** external data declaration *****************************/

/********************** external functions declaration ************************/
extern void task_lcd_init(void *parameters);
extern void task_lcd_update(void *parameters);

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_LCD_H_ */

/********************** end of file ******************************************/
