/*
 * Analizador de espectro - Taller de Sistemas Embebidos (TA134)
 * Implementacion de calculo de 8 bandas espectrales y frecuencia pico.
 */

#include "bands.h"

/* Limites superiores de bins por banda (escala cuasi-logaritmica para k_max = 64) */
static const uint8_t band_bin_limits[BANDS_QTY] = {
    2u,   /* Banda 0: bins 1..2   (Sub-graves) */
    4u,   /* Banda 1: bins 3..4   (Graves) */
    7u,   /* Banda 2: bins 5..7   (Graves altos) */
    12u,  /* Banda 3: bins 8..12  (Medios graves) */
    20u,  /* Banda 4: bins 13..20 (Medios) */
    32u,  /* Banda 5: bins 21..32 (Medios altos) */
    48u,  /* Banda 6: bins 33..48 (Presencia) */
    64u   /* Banda 7: bins 49..64 (Brillo / Agudos) */
};

/* Umbral de magnitud para encender los 8 LEDs de una columna (ajustar segun ganancia) */
#define BAND_FULL_SCALE_MAG     1200u

void Bands_Calc(const uint16_t *magnitud, uint32_t k_max, uint8_t *bandas_out)
{
    uint8_t b;
    uint32_t bin_start = 1u;
    uint32_t bin_end;
    uint32_t k;
    uint32_t max_mag;
    uint32_t level;

    for (b = 0u; BANDS_QTY > b; b++)
    {
        bin_end = band_bin_limits[b];
        if (bin_end > k_max)
        {
            bin_end = k_max;
        }

        max_mag = 0u;
        for (k = bin_start; k <= bin_end; k++)
        {
            if (magnitud[k] > max_mag)
            {
                max_mag = magnitud[k];
            }
        }

        /* Escalar magnitud de 0 a 8 LEDs */
        level = (max_mag * BANDS_MAX_LEVEL) / BAND_FULL_SCALE_MAG;
        if (BANDS_MAX_LEVEL < level)
        {
            level = BANDS_MAX_LEVEL;
        }

        bandas_out[b] = (uint8_t)level;
        bin_start = bin_end + 1u;
    }
}

uint16_t Bands_Get_Peak_Freq(const uint16_t *magnitud, uint32_t k_max, uint32_t fs_hz, uint32_t n_fht)
{
    uint32_t k;
    uint32_t peak_bin = 1u;
    uint16_t peak_val = 0u;

    for (k = 1u; k <= k_max; k++)
    {
        if (magnitud[k] > peak_val)
        {
            peak_val = magnitud[k];
            peak_bin = k;
        }
    }

    return (uint16_t)((peak_bin * fs_hz) / n_fht);
}
