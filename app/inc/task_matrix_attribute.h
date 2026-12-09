#ifndef TASK_MATRIX_ATTRIBUTE_H_
#define TASK_MATRIX_ATTRIBUTE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

#define MATRIX_COLS_QTY     8u
#define MATRIX_ROWS_QTY     8u
#define MATRIX_BANDS_QTY    8u

typedef enum
{
    MATRIX_OFF = 0,
    MATRIX_ESPECTRO
} task_matrix_mode_t;

typedef enum
{
    EV_MAT_IDLE = 0,
    EV_MAT_SET_MODE,
    EV_MAT_UPDATE_BANDS
} task_matrix_event_t;

typedef struct
{
    uint32_t            tick;
    task_matrix_mode_t  mode;
    task_matrix_event_t event;
    bool                flag;
    uint8_t             bands[MATRIX_BANDS_QTY];
    uint8_t             perfil;
    uint8_t             brillo;
} task_matrix_dta_t;

extern task_matrix_dta_t task_matrix_dta;

extern void put_actuator_matrix(task_matrix_mode_t mode);
extern void put_actuator_matrix_bands(const uint8_t bands[MATRIX_BANDS_QTY]);
extern void task_matrix_set_config(uint8_t perfil, uint8_t brillo);
extern void task_matrix_dma_cplt_callback(void);

#ifdef __cplusplus
}
#endif

#endif /* TASK_MATRIX_ATTRIBUTE_H_ */
