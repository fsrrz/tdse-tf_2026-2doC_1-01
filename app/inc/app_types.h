#ifndef APP_TYPES_H_
#define APP_TYPES_H_

#include <stdint.h>

#ifndef FS_HZ
#define FS_HZ           32000u  /* Frecuencia de muestreo ADC1 (TIM3) */
#endif

#ifndef N_BINS_UTILES
#define N_BINS_UTILES   64u
#endif

#ifndef N_BANDAS
#define N_BANDAS        8u
#endif

typedef enum { MODO_NORMAL, MODO_SETUP, MODO_FALLA } modo_t;

typedef struct {                    /* lo setean las ISR, lo consumen las tareas */
    volatile uint8_t  tick_1ms;
    volatile int8_t   adc_bloque;       /* -1 ninguno, 0 mitad A, 1 mitad B */
    volatile uint8_t  led_dma_libre, i2c_libre, uart_libre;
    volatile uint16_t bloques_perdidos; /* llego otro bloque sin procesar el anterior */
} flags_t;

typedef struct {
    uint16_t mag[N_BINS_UTILES + 1u];   /* bins 0..64 */
    uint8_t  nivel[N_BANDAS];           /* 0..8 por barra */
    uint16_t bin_pico;                  /* bin de maxima amplitud (1..64) */
    uint16_t freq_pico_hz;              /* f_pico = bin_pico * FS_HZ / N_FHT */
} espectro_t;

typedef struct {                        /* se guarda en flash, tamano par (10 bytes) */
    uint16_t magic;
    uint8_t  version;
    uint8_t  modo;
    uint16_t ganancia;
    uint8_t  perfil;
    uint8_t  brillo;
    uint16_t crc16;
} config_t;

typedef struct { uint8_t cnt, estable, flanco; } debounce_t;  /* uno por entrada */

#endif /* APP_TYPES_H_ */
