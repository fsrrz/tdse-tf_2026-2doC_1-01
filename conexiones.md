# Manual de Conexionado y Mapa de Pines — Analizador de Espectro

Guía de pinout y cableado físico para la placa **STM32 NUCLEO-F103RB** utilizando los conectores Arduino (`CN5`, `CN6`, `CN8` y `CN9`) y *ST Morpho* (`CN7` y `CN10`) hacia protoboard y placa perforada (*shield*). La asignación de entradas y salidas digitales se encuentra mapeada en `Core/Inc/board.h`.

---

## 1. Mapa de Pines (Resumen)

### 1.1. Entradas (Inputs)

Todas las entradas digitales utilizan resistencia *pull-up* interna (activas en bajo / `RESET`): un terminal va al pin de la Nucleo y el otro a `GND`. Las entradas analógicas deben mantenerse estrictamente entre `0 V` y `3,3 V`.

| Componente | Puerto / Pin MCU | Conector | Estado Lógico / Función | Notas |
| :--- | :--- | :--- | :--- | :--- |
| **Botón OK (`BTN_OK`)** | `GPIOB`, `PIN_4` (`PB4`) | `CN9` Pin 6 (`D5`) | `RESET` (Bajo) | Pulsador de confirmación en `SET_UP` (guardado en Flash). |
| **DIP Switch 0 (`DIP_SW0`)** | `GPIOB`, `PIN_5` (`PB5`) | `CN9` Pin 5 (`D4`) | `RESET` (Bajo) | Selector de modo (`NORMAL` / `SET_UP`). |
| **DIP Switch 1 (`DIP_SW1`)** | `GPIOB`, `PIN_10` (`PB10`) | `CN9` Pin 7 (`D6`) | `RESET` (Bajo) | Perfil de visualización (bit 0). |
| **DIP Switch 2 (`DIP_SW2`)** | `GPIOC`, `PIN_7` (`PC7`) | `CN5` Pin 2 (`D9`) | `RESET` (Bajo) | Perfil de visualización (bit 1). |
| **DIP Switch 3 (`DIP_SW3`)** | `GPIOB`, `PIN_6` (`PB6`) | `CN5` Pin 3 (`D10`) | `RESET` (Bajo) | Reservada (sin uso en esta versión). |
| **Audio acondicionado** | `GPIOA`, `PIN_0` (`PA0`) | `CN8` Pin 1 (`A0`) | Analógico (`ADC1_IN0`) | Señal de línea con offset de `1,65 V` (muestreo a 32 kHz por DMA). |
| **Potenciómetro ganancia** | `GPIOA`, `PIN_1` (`PA1`) | `CN8` Pin 2 (`A1`) | Analógico (`ADC2_IN1`) | Cursor de potenciómetro lineal de 10 kΩ (`B10K`). |

### 1.2. Salidas (Outputs)

Todas las salidas discretas de indicación son activas en alto (`SET`).

| Componente | Puerto / Pin MCU | Conector | Estado Lógico / Función | Notas |
| :--- | :--- | :--- | :--- | :--- |
| **LED_RUN (`LD2`)** | `GPIOA`, `PIN_5` (`PA5`) | `CN5` Pin 6 (`D13`) | `SET` (Alto) | LED verde integrado en la Nucleo (indicador de modo `NORMAL`). Sin cableado externo. |
| **Buzzer (`BUZZ`)** | `GPIOA`, `PIN_6` (`PA6`) | `CN5` Pin 5 (`D12`) | `SET` (Alto) | Alarma sonora en `MODO_FALLA`, comandada vía transistor NPN `BC547`. |
| **Matriz WS2812B (`DIN`)** | `GPIOA`, `PIN_8` (`PA8`) | `CN9` Pin 8 (`D7`) | PWM (`TIM1_CH1`) | Señal PWM de 800 kHz por DMA hacia buffer `SN74AHCT125N`. |
| **LCD RS (`LCD_RS`)** | `GPIOB`, `PIN_8` (`PB8`) | `CN5` Pin 10 (`D15`) | `GPIO_Output` | Selección de registro (`RS`) del display LCD 16×2. |
| **LCD Enable (`LCD_E`)** | `GPIOB`, `PIN_9` (`PB9`) | `CN5` Pin 9 (`D14`) | `GPIO_Output` | Habilitación (`E`) del display LCD 16×2. |
| **LCD D4 (`LCD_D4`)** | `GPIOB`, `PIN_0` (`PB0`) | `CN8` Pin 4 (`A3`) | `GPIO_Output` | Bus de datos paralelo de 4 bits (bit 4). |
| **LCD D5 (`LCD_D5`)** | `GPIOB`, `PIN_1` (`PB1`) | `CN10` Pin 24 (*Morpho*) | `GPIO_Output` | Bus de datos paralelo de 4 bits (bit 5). |
| **LCD D6 (`LCD_D6`)** | `GPIOB`, `PIN_2` (`PB2`) | `CN10` Pin 22 (*Morpho*) | `GPIO_Output` | Bus de datos paralelo de 4 bits (bit 6). |
| **LCD D7 (`LCD_D7`)** | `GPIOB`, `PIN_7` (`PB7`) | `CN7` Pin 21 (*Morpho*) | `GPIO_Output` | Bus de datos paralelo de 4 bits (bit 7). |

### 1.3. Buses de Comunicación y Pines Reservados

| Bus / Interfaz | Pines MCU | Conectores | Módulo / Uso |
| :--- | :--- | :--- | :--- |
| **`USART1`** (`TX` / `RX`) | `PA9` / `PA10` | `CN5` Pin 1 (`D8`) / `CN9` Pin 3 (`D2`) | Módulo Bluetooth BLE `HM-10` a 9600 baudios (TX/RX cruzados). |
| **`USART2`** (`TX` / `RX`) | `PA2` / `PA3` | *ST-Link* | Reservado para *Virtual COM* de depuración por USB. |
| **`SWD`** (`SWDIO`/`SWCLK`/`SWO`) | `PA13` / `PA14` / `PB3` | *ST-Link* | Reservado para programación y depuración *on-chip*. |

---

## 2. Detalle de Cableado por Módulo

### 2.1. Etapa Analógica (Audio y Potenciómetro)

- **Audio (`PA0` / `A0`):** Conectar la salida de la etapa acondicionadora compuesta por jack estéreo de 3,5 mm, red sumadora `L+R`, capacitor de acople, divisor resistivo a `1,65 V`, filtro RC pasa-bajos *anti-aliasing* y diodos *Schottky* de protección hacia `3,3 V` y `GND`.
- **Potenciómetro (`PA1` / `A1`):** Conectar los extremos del potenciómetro lineal de 10 kΩ a `3,3 V` y `GND`, y el cursor central a `A1` con un capacitor cerámico de 100 nF a `GND` para filtrar ruido.

### 2.2. Matriz LED WS2812B 8×8 y Buffer `SN74AHCT125N`

Dado que `PA8` entrega `3,3 V` y la matriz WS2812B alimentada a `5 V` requiere al menos `3,5 V` para reconocer un nivel alto, la señal PWM de 800 kHz se adapta mediante un canal del integrado `SN74AHCT125N` (DIP-14).

| Señal / Terminal | Origen / Pin | Conexión física |
| :--- | :--- | :--- |
| Datos PWM (`TIM1_CH1`) | `PA8` (`CN9` Pin 8 / `D7`) | Pin 2 (`1A`) del `SN74AHCT125N`. |
| Habilitación (`1OE`) | Pin 1 del `SN74AHCT125N` | Fijo a `GND` (activo en bajo). |
| Salida buffer (`1Y`) a `DIN` | Pin 3 del `SN74AHCT125N` | En serie con resistencia de 330 Ω hacia el pin `DIN` de la matriz. |
| Alimentación `SN74AHCT125N` | Pines 14 (`VCC`) y 7 (`GND`) | Pin 14 a `+5V_EXT` con capacitor de 100 nF a `GND`; pin 7 a `GND`. Conectar a `GND` las entradas sin usar (pines 4, 5, 9, 10, 12 y 13). |
| Alimentación matriz 8×8 | Bornera de la matriz | Directo a fuente externa de `5 V` (2–3 A), con capacitor electrolítico de 470 µF a 1000 µF (16 V) en paralelo cerca de la matriz. |

### 2.3. Display LCD 16×2 (Control Paralelo de 4 bits — HD44780)

El display se controla directamente por GPIO en interfaz de 4 bits (`RS`, `E`, `D4`–`D7`), sin expansor I2C.

| Pin LCD | Señal / Etiqueta | Pin MCU | Conector | Conexión |
| :--- | :--- | :--- | :--- | :--- |
| Pin 1 | `VSS` (`GND`) | — | `CN6` / `CN5` | Tierra común. |
| Pin 2 | `VDD` (`+5 V`) | — | `CN6` Pin 5 (`5V`) | Alimentación lógica de `5 V`. |
| Pin 3 | `V0` (Contraste) | — | Protoboard / Shield | Cursor de potenciómetro/preset de 10 kΩ entre `5V` y `GND` para ajustar contraste. |
| Pin 4 | `RS` (`LCD_RS`) | `PB8` | `CN5` Pin 10 (`D15`) | Selección de comando (`0`) o dato (`1`). |
| Pin 5 | `RW` (Read/Write) | — | `CN6` / `CN5` | Fijo a `GND` (solo escritura). |
| Pin 6 | `E` (`LCD_E`) | `PB9` | `CN5` Pin 9 (`D14`) | Pulso de habilitación (*Enable*). |
| Pines 7–10 | `D0`–`D3` | — | — | Sin conectar (no utilizados en modo de 4 bits). |
| Pin 11 | `D4` (`LCD_D4`) | `PB0` | `CN8` Pin 4 (`A3`) | Bit 4 del bus de datos. |
| Pin 12 | `D5` (`LCD_D5`) | `PB1` | `CN10` Pin 24 (*ST Morpho*) | Bit 5 del bus de datos. |
| Pin 13 | `D6` (`LCD_D6`) | `PB2` | `CN10` Pin 22 (*ST Morpho*) | Bit 6 del bus de datos. |
| Pin 14 | `D7` (`LCD_D7`) | `PB7` | `CN7` Pin 21 (*ST Morpho*) | Bit 7 del bus de datos. |
| Pin 15 | `A` (`LED+` Backlight) | — | `CN6` Pin 5 (`5V`) | Luz de fondo a `5 V` (con resistencia limitadora de 100 Ω–220 Ω si el módulo no la incluye). |
| Pin 16 | `K` (`LED-` Backlight) | — | `CN6` / `CN5` | Tierra común. |

> Al fijar `RW` a `GND`, los 6 pines del STM32 trabajan exclusivamente como salidas unidireccionales. Los `3,3 V` del microcontrolador superan el umbral mínimo de nivel alto ($V_{IH} \ge 2,2\text{ V}$) del controlador HD44780 alimentado a `5 V`, sin riesgo de retorno de `5 V` hacia la Nucleo.

### 2.4. Módulo Bluetooth BLE (`HM-10`)

| Pin HM-10 | Pin MCU | Conector | Conexión |
| :--- | :--- | :--- | :--- |
| `RXD` | `PA9` | `CN5` Pin 1 (`D8`) | `USART1_TX` del STM32 al `RXD` del HM-10. |
| `TXD` | `PA10` | `CN9` Pin 3 (`D2`) | `USART1_RX` del STM32 al `TXD` del HM-10. |
| `VCC` | — | `CN6` Pin 5 (`5V`) o Pin 4 (`3V3`) | Usar `5V` si la placa incluye regulador (3,6–6 V); usar `3V3` si es el módulo sin regulador. Las líneas `TX`/`RX` operan siempre a `3,3 V`. |
| `GND` | — | `CN6` / `CN5` | Tierra común. |

### 2.5. Indicador Sonoro (Buzzer Activo)

- **Buzzer (`PA6` / `D12`):** Conectar una resistencia de 1 kΩ desde `D12` a la base de un transistor `BC547`, emisor a `GND` y colector al terminal negativo del buzzer de 5 V. El positivo del buzzer va a `5V` (`CN6` Pin 5).

---

## 3. Alimentación y Tierras

| Línea | Origen | Pines | Qué alimenta |
| :--- | :--- | :--- | :--- |
| **`+3,3 V`** | `CN6` | Pin 4 (`3V3`) | Etapa analógica (divisor de `1,65 V` y diodos) y potenciómetro de 10 kΩ. |
| **`+5 V` (Nucleo)** | `CN6` | Pin 5 (`5V`) | Display LCD 16×2 (`VDD` y *backlight*), buzzer de 5 V (por `BC547`) y `HM-10` (si trae regulador). |
| **`+5V_EXT`** | Fuente externa (`5 V` / 2–3 A) | Borne positivo (`+`) | Exclusivamente la matriz WS2812B 8×8 y el pin 14 (`VCC`) del `SN74AHCT125N`. |
| **`GND` (Común)** | `CN6` / `CN5` + Fuente externa | `CN6`: pines 6 y 7 / `CN5`: pin 7 | Unir todas las tierras en un mismo nodo: Nucleo, riel negativo de la placa y negativo (`-`) de la fuente externa. |

> **Importante:** Nunca unir el positivo de la fuente externa (`+5V_EXT`) con el pin `5V` de `CN6` mientras la Nucleo esté conectada por USB a la PC. Solo se unen las tierras (`GND`) para compartir referencia de tensión sin dañar la placa ni el puerto USB.

---

## 4. Configuración de Periféricos y DMA (STM32CubeMX)

Resumen de los parámetros configurados en `AnalizadorEspectro.ioc` (`SYSCLK` en 72 MHz, reloj de ADC en 12 MHz y `Stack` en `0x800`).

### Canales de `DMA1` y Prioridades NVIC

| Canal DMA1 | Periférico | Modo / Ancho | Prioridad DMA / NVIC | Función |
| :--- | :--- | :--- | :--- | :--- |
| Canal 1 | `ADC1` | Circular, 16 bits | Low / 0 | Doble buffer de 512 muestras de audio a 32 kHz. |
| Canal 2 | `TIM1_CH1` | Normal, 16 bits | Low / 0 | Trama PWM de 800 kHz hacia la matriz WS2812B. |
| Canal 4 | `USART1_TX` | Normal, 8 bits | Low / 0 | Envío no bloqueante de telemetría al `HM-10`. |

### Parámetros Clave de Periféricos

| Periférico | Configuración en `.ioc` | Notas |
| :--- | :--- | :--- |
| **`TIM3`** | `Prescaler = 8`, `Period = 249`, `Trigger = Update` | Dispara `ADC1` a 32 kHz exactos ($72\text{ MHz} / 2250$). |
| **`TIM1` (CH1)** | `Prescaler = 0`, `Period = 89`, `PA8` en *Medium Speed* | Genera PWM a 800 kHz ($72\text{ MHz} / 90$) para WS2812B. |
| **`ADC1` / `ADC2`** | 12 bits, `Sampling Time = 71,5` ciclos | `ADC1` disparado por `TIM3` (`PA0`); `ADC2` por software (`PA1`). |
| **`GPIO` (LCD 4 bits)** | `PB8` (`LCD_RS`), `PB9` (`LCD_E`), `PB0`–`PB2` (`LCD_D4`–`D6`), `PB7` (`LCD_D7`) | Salidas *Push-Pull* (*Low Speed*) para manejo paralelo de 4 bits. |
| **`USART1`** | Asíncrono, 9600 baudios, NVIC en prioridad 0 | Comunicación BLE con `HM-10` (`PA9` / `PA10`). |
| **Reservados** | `USART2` (`PA2`/`PA3`) y `SWD` (`PA13`/`PA14`/`PB3`) | Libres para *Virtual COM* y depuración por ST-Link. |
