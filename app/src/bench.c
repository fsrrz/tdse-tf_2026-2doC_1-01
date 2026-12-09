#ifdef APP_BENCHMARK

#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "fht.h"

#define N_MUESTRAS    N_FHT
#define Q15_MAX       32767.0
#define Q15_MIN       -32768
#define PERIODOS_1    20      /* bin 20 -> 2500 Hz a fs = 32 kHz */
#define PERIODOS_2    40      /* bin 40 -> 5000 Hz a fs = 32 kHz */
#define PESO_1        5.0
#define PESO_2        5.0
#define AMPLITUD_BASE (0.30 * 32767.0)
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif


void generar_senal_q15(int16_t *buffer)
{
    for (int n = 0; n < N_MUESTRAS; n++) {
        double s1 = PESO_1 * sin(2.0 * M_PI * PERIODOS_1 * n / N_MUESTRAS);
        double s2 = PESO_2 * sin(2.0 * M_PI * PERIODOS_2 * n / N_MUESTRAS);

        long muestra = lround(AMPLITUD_BASE * (s1 + s2));

        // Saturación (clipping) al rango válido de Q15
        if (muestra > Q15_MAX) {
            muestra = Q15_MAX;
        } else if (muestra < Q15_MIN) {
            muestra = Q15_MIN;
        }

        buffer[n] = (int16_t)muestra;
    }
}

void Generar_Ruido_Sintetico(int16_t *buffer) {
    // srand(1234); // Opcional: fijar semilla para que sea determinista
    for (uint16_t i = 0; i < N_FHT; i++) {
        // Genera valores aleatorios en todo el rango Q15 (-32768 a 32767)
        buffer[i] = (int16_t)(rand() % 65536 - 32768);
    }
}

#endif
