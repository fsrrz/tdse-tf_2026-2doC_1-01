#ifndef FHT_H
#define FHT_H

#include <stdint.h>

#define N_FHT    256u
#define HALF_N   128u

/* Copia los valores de las LUT a RAM. Se llama una vez al inicio antes de la primera FHT. */

void Twiddle_Init(void);

/* FHT de 256 puntos en Q15. La entrada queda intacta.
 * in: 256 muestras con signo.
 * out: 256 coeficientes, escalados por 1/256. */

void FHT_256_Calc(const int16_t *in, int16_t *out);

/* Magnitud aproximada (alpha max + beta min) de los bins 0 a k_max.
 * Para fs = 32 kHz y 0-8 kHz, k_max = 64.
 * Magnitud debe tener al menos k_max + 1 elementos; k_max ≤ 127 */
void FHT_Obtener_Magnitud_Aprox(const int16_t *fht_out, uint16_t *magnitud, uint32_t k_max);

#endif /* FHT_H */
