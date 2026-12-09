#include "main.h"
#include "storage.h"

#define FLASH_CONFIG_ADDR       0x0801FC00UL    /* Pagina 127 (1 KB) del STM32F103RB */
#define FLASH_MAGIC_NUMBER      0xA55A1234UL
#define FLASH_CFG_VERSION       1u

#define DEFAULT_GANANCIA        50u
#define DEFAULT_PERFIL          0u
#define DEFAULT_BRILLO          80u

typedef struct {
    uint32_t magic;
    uint8_t  ganancia;
    uint8_t  perfil;
    uint8_t  brillo;
    uint8_t  reserved;          /* Padding para mantener tamano par (8 bytes) */
} sys_flash_cfg_t;

void storage_default(config_t *cfg)
{
    if (NULL == cfg)
    {
        return;
    }

    cfg->magic    = (uint16_t)(FLASH_MAGIC_NUMBER & 0xFFFFu);
    cfg->version  = FLASH_CFG_VERSION;
    cfg->modo     = (uint8_t)MODO_NORMAL;
    cfg->ganancia = DEFAULT_GANANCIA;
    cfg->perfil   = DEFAULT_PERFIL;
    cfg->brillo   = DEFAULT_BRILLO;
    cfg->crc16    = 0u;
}

bool storage_load(config_t *cfg)
{
    uint8_t g, p, b;

    if (NULL == cfg)
    {
        return false;
    }

    storage_default(cfg);
    cargar_flash(&g, &p, &b);

    cfg->ganancia = g;
    cfg->perfil   = p;
    cfg->brillo   = b;

    return (FLASH_MAGIC_NUMBER == ((const sys_flash_cfg_t *)FLASH_CONFIG_ADDR)->magic);
}

void cargar_flash(uint8_t *ganancia, uint8_t *perfil, uint8_t *brillo)
{
    const sys_flash_cfg_t *p_flash = (const sys_flash_cfg_t *)FLASH_CONFIG_ADDR;

    if ((FLASH_MAGIC_NUMBER == p_flash->magic) &&
        (100u >= p_flash->ganancia) &&
        (2u >= p_flash->perfil) &&
        (100u >= p_flash->brillo))
    {
        *ganancia = p_flash->ganancia;
        *perfil   = p_flash->perfil;
        *brillo   = p_flash->brillo;
    }
    else
    {
        /* Valores por defecto si la Flash nunca fue escrita o tiene datos invalidos */
        *ganancia = DEFAULT_GANANCIA;
        *perfil   = DEFAULT_PERFIL;
        *brillo   = DEFAULT_BRILLO;
    }
}

bool storage_save(const storage_cfg_t *cfg)
{
    FLASH_EraseInitTypeDef erase_init;
    uint32_t page_error = 0u;
    sys_flash_cfg_t data;
    const uint16_t *p_halfword;
    uint32_t i;
    HAL_StatusTypeDef status;

    if (NULL == cfg)
    {
        return false;
    }

    data.magic    = FLASH_MAGIC_NUMBER;
    data.ganancia = cfg->ganancia;
    data.perfil   = cfg->perfil;
    data.brillo   = cfg->brillo;
    data.reserved = 0xFFu;

    HAL_FLASH_Unlock();

    /* 1. Borrar la pagina 127 completa (1024 bytes) */
    erase_init.TypeErase   = FLASH_TYPEERASE_PAGES;
    erase_init.PageAddress = FLASH_CONFIG_ADDR;
    erase_init.NbPages     = 1u;

    status = HAL_FLASHEx_Erase(&erase_init, &page_error);
    if ((HAL_OK != status) || (0xFFFFFFFFUL != page_error))
    {
        HAL_FLASH_Lock();
        return false;
    }

    /* 2. Escribir los 8 bytes de sys_flash_cfg_t de a media palabra (uint16_t) */
    p_halfword = (const uint16_t *)&data;
    for (i = 0u; (sizeof(sys_flash_cfg_t) / 2u) > i; i++)
    {
        status = HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD,
                                   FLASH_CONFIG_ADDR + (i * 2u),
                                   p_halfword[i]);
        if (HAL_OK != status)
        {
            HAL_FLASH_Lock();
            return false;
        }
    }

    HAL_FLASH_Lock();
    return true;
}
