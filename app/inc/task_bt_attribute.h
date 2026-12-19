/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Atributos, estados, eventos e interfaz de ordenes de task_bt.
 */

#ifndef TASK_BT_ATTRIBUTE_H_
#define TASK_BT_ATTRIBUTE_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions *******************************************/
#include <stdbool.h>
#include <stdint.h>

/********************** macros ***********************************************/
#define BT_TX_BUF_LEN       64u
#define BT_BANDS_QTY        8u

/********************** typedef **********************************************/
/* Modos de operacion Bluetooth ordenados por task_system */
typedef enum task_bt_mode {BT_OFF,
                           BT_TELEMETRIA_ON,
                           BT_ALERTA_FALLA,
                           BT_MODE_QTY,
                          } task_bt_mode_t;

/* Events to excite Task BT */
typedef enum task_bt_ev {EV_BT_IDLE,
                         EV_BT_SET_MODE,
                         EV_BT_SEND_TELEMETRY,
                        } task_bt_ev_t;

/* States of Task BT */
typedef enum task_bt_st {ST_BT_IDLE,
                         ST_BT_TRANSMITTING,
                        } task_bt_st_t;

typedef struct
{
    uint32_t        tick;
    task_bt_st_t    state;
    task_bt_ev_t    event;
    bool            flag;

    /* Modo activo y datos de telemetria */
    task_bt_mode_t  mode;
    uint16_t        freq_pico_hz;
    uint8_t         bands[BT_BANDS_QTY];

    /* Buffer de transmision y control de DMA */
    char            tx_buf[BT_TX_BUF_LEN];
    uint16_t        tx_len;
    bool            tx_busy;
} task_bt_dta_t;

/********************** external data declaration ****************************/
extern task_bt_dta_t task_bt_dta;

/********************** external functions declaration ***********************/
extern void put_actuator_bt(task_bt_mode_t mode);
extern void put_actuator_bt_telemetry(uint16_t freq_pico_hz, const uint8_t bands[BT_BANDS_QTY]);
extern void task_bt_tx_cplt_callback(void);

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_BT_ATTRIBUTE_H_ */

/********************** end of file ******************************************/
