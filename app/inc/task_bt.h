/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Controlador no bloqueante para modulo Bluetooth HM-10 (USART1 + DMA).
 */

#ifndef TASK_BT_H_
#define TASK_BT_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions ********************************************/

/********************** macros ************************************************/

/********************** typedef ***********************************************/

/********************** external data declaration *****************************/

/********************** external functions declaration ************************/
extern void task_bt_init(void *parameters);
extern void task_bt_update(void *parameters);

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_BT_H_ */

/********************** end of file ******************************************/
