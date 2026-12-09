/*
 * Copyright (c) 2026 Juan Manuel Cruz <jcruz@fi.uba.ar> <jcruz@frba.utn.edu.ar>.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived from
 *    this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
 * STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
 * IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 * @author : Juan Manuel Cruz <jcruz@fi.uba.ar> <jcruz@frba.utn.edu.ar>
 */

#ifndef TASK_SYSTEM_ATTRIBUTE_H_
#define TASK_SYSTEM_ATTRIBUTE_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions *******************************************/
#include <stdbool.h>
#include <stdint.h>
/********************** macros ***********************************************/

/********************** typedef **********************************************/
/* Events to excite Task System */
typedef enum task_system_ev {EV_SYS_BUF_READY,
							 EV_SYS_DSP_DONE,
							 EV_SYS_CLIPPING_CRITICO,
							 EV_SYS_SENAL_EN_RANGO,
							 EV_SYS_DP0_PRESSED,
							 EV_SYS_DP0_NOT_PRESSED,
							 EV_SYS_DP1_PRESSED,
							 EV_SYS_DP1_NOT_PRESSED,
							 EV_SYS_DP2_PRESSED,
							 EV_SYS_DP2_NOT_PRESSED,
							 EV_SYS_FLASH_OK,
							 EV_SYS_BTN_OK_PRESSED,
							 EV_SYS_BTN_OK_NOT_PRESSED,
							 EV_SYS_IDLE,
							} task_system_ev_t;

/* State of Task System */
typedef enum task_system_st {ST_SYS_ADQUISICION_ACTIVA,
							 ST_SYS_PROCESAR_FHT,
							ST_SYS_ACTUALIZAR_SALIDAS,
							ST_SYS_ALERTA_SATURACION,
							ST_SYS_EDITAR_PARAMETROS,
							ST_SYS_GUARDAR_FLASH,
} task_system_st_t;

typedef struct
{
    uint32_t            tick;
    task_system_st_t    state;
    task_system_ev_t    event;
    bool                flag;
    uint8_t ganancia;
    uint8_t perfil;
    uint8_t brillo;
} task_system_dta_t;

/********************** external data declaration ****************************/
extern task_system_dta_t task_system_dta_list[];

/********************** external functions declaration ***********************/

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_SYSTEM_ATTRIBUTE_H_ */

/********************** end of file ******************************************/
