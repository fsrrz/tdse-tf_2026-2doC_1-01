/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Agrupacion de bins espectrales en 8 bandas y calculo de frecuencia pico.
 */

#ifndef BANDS_H_
#define BANDS_H_

#include <stdint.h>

#define BANDS_QTY       8u
#define BANDS_MAX_LEVEL 8u

/* Calcula las 8 barras (0..8) a partir de las magnitudes de la FHT.
 * magnitud: vector de k_max + 1 elementos generado por FHT_Obtener_Magnitud_Aprox.
 * k_max: ultimo bin valido (ej. 64 para fs=32kHz o 127 para fs=16kHz hasta 8kHz).
 * bandas_out: vector de 8 elementos con niveles escalados de 0 a 8. */
void Bands_Calc(const uint16_t *magnitud, uint32_t k_max, uint8_t *bandas_out);

/* Devuelve la frecuencia en Hz del bin con mayor amplitud (ignorando DC, bin 0). */
uint16_t Bands_Get_Peak_Freq(const uint16_t *magnitud, uint32_t k_max, uint32_t fs_hz, uint32_t n_fht);

#endif /* BANDS_H_ */
