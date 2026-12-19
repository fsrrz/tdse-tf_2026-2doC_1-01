/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Mapa de pines y niveles logicos (los nombres vienen de las User Labels de CubeMX).
 */

#ifndef BOARD_H_
#define BOARD_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions ********************************************/
#include "main.h"

/********************** macros ************************************************/
/* Etiquetas requeridas en el .ioc: BTN_OK, DIP_SW0..DIP_SW3, LD2, BUZZ */

/* Entrada: pulsador (activo en bajo, pull-up interno) */
#define BTN_OK_PIN          BTN_OK_Pin
#define BTN_OK_PORT         BTN_OK_GPIO_Port
#define BTN_OK_PRESSED      GPIO_PIN_RESET
#define BTN_OK_HOVER        GPIO_PIN_SET

/* Entradas: DIP switches (activos en bajo, pull-up interno) */
#define DIP_SW0_PIN         DIP_SW0_Pin
#define DIP_SW0_PORT        DIP_SW0_GPIO_Port
#define DIP_SW1_PIN         DIP_SW1_Pin
#define DIP_SW1_PORT        DIP_SW1_GPIO_Port
#define DIP_SW2_PIN         DIP_SW2_Pin
#define DIP_SW2_PORT        DIP_SW2_GPIO_Port
#define DIP_SW3_PIN         DIP_SW3_Pin
#define DIP_SW3_PORT        DIP_SW3_GPIO_Port
#define DIP_ON              GPIO_PIN_RESET
#define DIP_OFF             GPIO_PIN_SET

/* Salida: LED RUN = LD2 de la Nucleo (activo en alto) */
#define LED_RUN_PIN         LD2_Pin
#define LED_RUN_PORT        LD2_GPIO_Port
#define LED_ON              GPIO_PIN_SET
#define LED_OFF             GPIO_PIN_RESET

/* Salida: buzzer activo, via transistor NPN (activo en alto) */
#define BUZZER_PIN          BUZZ_Pin
#define BUZZER_PORT         BUZZ_GPIO_Port
#define BUZZER_ON           GPIO_PIN_SET
#define BUZZER_OFF          GPIO_PIN_RESET

/********************** typedef ***********************************************/

/********************** external data declaration *****************************/

/********************** external functions declaration ************************/

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* BOARD_H_ */

/********************** end of file ******************************************/
