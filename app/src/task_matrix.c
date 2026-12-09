#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "main.h"
#include "task_matrix_attribute.h"
#include "task_matrix.h"

#define MATRIX_COLS         8u
#define MATRIX_ROWS         8u
#define MATRIX_LEDS         (MATRIX_COLS * MATRIX_ROWS)

// a 72 MHz con ARR=89 cada tick son ~13.9 ns (periodo total 1.25 us)
#define WS_BIT_1            60u
#define WS_BIT_0            29u
#define WS_RESET_SLOTS      50u
#define PWM_BUF_LEN         ((MATRIX_LEDS * 24u) + WS_RESET_SLOTS)

// cambiar a 0 si la matriz tiene filas lineales en vez de zigzag
#define MATRIX_ZIGZAG       1

extern TIM_HandleTypeDef htim1;

static uint16_t pwm_buf[PWM_BUF_LEN];
static uint8_t  band_levels[MATRIX_COLS];
static uint8_t  cfg_perfil = 0u;
static uint8_t  cfg_brillo = 50u;

static task_matrix_mode_t current_mode = MATRIX_OFF;
static volatile bool dma_busy = false;
static bool dirty = true;

static uint8_t led_index(uint8_t col, uint8_t row)
{
#if MATRIX_ZIGZAG
    if ((row & 1u) != 0u)
    {
        return (uint8_t)((row * MATRIX_COLS) + (MATRIX_COLS - 1u - col));
    }
#endif
    return (uint8_t)((row * MATRIX_COLS) + col);
}

static void get_led_color(uint8_t col, uint8_t row, uint8_t *r, uint8_t *g, uint8_t *b)
{
    uint8_t raw_r = 0u, raw_g = 0u, raw_b = 0u;

    switch (cfg_perfil)
    {
        case 1u:
            // perfil frio: azul abajo, cyan al medio, violeta arriba
            if (row < 3u)      { raw_r = 0u;   raw_g = 30u;  raw_b = 200u; }
            else if (row < 6u) { raw_r = 0u;   raw_g = 180u; raw_b = 200u; }
            else               { raw_r = 160u; raw_g = 0u;   raw_b = 220u; }
            break;

        case 2u:
            // perfil calido: amarillo -> naranja -> rojo
            if (row < 3u)      { raw_r = 200u; raw_g = 160u; raw_b = 0u; }
            else if (row < 6u) { raw_r = 220u; raw_g = 60u;  raw_b = 0u; }
            else               { raw_r = 240u; raw_g = 0u;   raw_b = 20u; }
            break;

        default:
            // perfil 0 (clasico vumetro): verde -> amarillo -> rojo
            if (row < 4u)      { raw_r = 0u;   raw_g = 200u; raw_b = 0u; }
            else if (row < 6u) { raw_r = 200u; raw_g = 150u; raw_b = 0u; }
            else               { raw_r = 220u; raw_g = 0u;   raw_b = 0u; }
            break;
    }

    (void)col;
    *r = (uint8_t)(((uint16_t)raw_r * cfg_brillo) / 100u);
    *g = (uint8_t)(((uint16_t)raw_g * cfg_brillo) / 100u);
    *b = (uint8_t)(((uint16_t)raw_b * cfg_brillo) / 100u);
}

static void write_led_pwm(uint8_t idx, uint8_t r, uint8_t g, uint8_t b)
{
    // el WS2812B recibe en orden GRB, MSB primero
    uint32_t grb = ((uint32_t)g << 16u) | ((uint32_t)r << 8u) | (uint32_t)b;
    uint16_t *p = &pwm_buf[(uint32_t)idx * 24u];

    for (uint8_t bit = 0u; bit < 24u; bit++)
    {
        p[bit] = (grb & (1UL << (23u - bit))) ? WS_BIT_1 : WS_BIT_0;
    }
}

static void build_frame(void)
{
    uint8_t col, row, r, g, b;

    for (col = 0u; col < MATRIX_COLS; col++)
    {
        for (row = 0u; row < MATRIX_ROWS; row++)
        {
            if ((current_mode == MATRIX_ESPECTRO) && (row < band_levels[col]))
            {
                get_led_color(col, row, &r, &g, &b);
            }
            else
            {
                r = 0u;
                g = 0u;
                b = 0u;
            }

            write_led_pwm(led_index(col, row), r, g, b);
        }
    }

    // cola en 0 para generar el pulso de reset (> 50 us)
    memset(&pwm_buf[MATRIX_LEDS * 24u], 0, WS_RESET_SLOTS * sizeof(uint16_t));
}

void task_matrix_init(void *parameters)
{
    (void)parameters;
    memset(band_levels, 0, sizeof(band_levels));
    memset(pwm_buf, 0, sizeof(pwm_buf));

    current_mode = MATRIX_OFF;
    dma_busy     = false;
    dirty        = true;
}

void task_matrix_update(void *parameters)
{
    (void)parameters;

    if (!dirty || dma_busy)
    {
        return;
    }

    build_frame();
    dirty    = false;
    dma_busy = true;

    if (HAL_TIM_PWM_Start_DMA(&htim1, TIM_CHANNEL_1, (uint32_t *)pwm_buf, PWM_BUF_LEN) != HAL_OK)
    {
        dma_busy = false;
    }
}

void task_matrix_set_config(uint8_t perfil, uint8_t brillo)
{
    cfg_perfil = (perfil < 3u) ? perfil : 0u;
    cfg_brillo = (brillo <= 100u) ? brillo : 100u;
    dirty = true;
}

void put_actuator_matrix(task_matrix_mode_t mode)
{
    if (current_mode != mode)
    {
        current_mode = mode;
        dirty = true;
    }
}

void put_actuator_matrix_bands(const uint8_t *bands)
{
    if (bands == NULL)
    {
        return;
    }

    for (uint8_t i = 0u; i < MATRIX_COLS; i++)
    {
        band_levels[i] = (bands[i] <= MATRIX_ROWS) ? bands[i] : MATRIX_ROWS;
    }

    dirty = true;
}

void task_matrix_dma_cplt_callback(void)
{
    HAL_TIM_PWM_Stop_DMA(&htim1, TIM_CHANNEL_1);
    dma_busy = false;
}
