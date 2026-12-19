#ifndef STORAGE_H_
#define STORAGE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
#include "app_types.h"

typedef struct {
    uint8_t ganancia;
    uint8_t perfil;
    uint8_t brillo;
} storage_cfg_t;

extern void cargar_flash(uint8_t *ganancia, uint8_t *perfil, uint8_t *brillo);
extern bool storage_load(config_t *cfg);
extern bool storage_save(const storage_cfg_t *cfg);
extern void storage_default(config_t *cfg);

#ifdef __cplusplus
}
#endif

#endif /* STORAGE_H_ */
