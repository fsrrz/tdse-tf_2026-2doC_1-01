<img width="762" height="292" alt="image" src="https://github.com/user-attachments/assets/f4169b6a-832d-42a4-a46d-fa6cc8cc8f36" />

# Analizador de Espectro de Audio en Tiempo Real con FHT

**Materia:** Taller de Sistemas Embebidos (TA134) — 2.º Cuatrimestre 2026    
**Integrantes:**
- MAIZARES BRUNO — Padrón: [112959]
- SORROZA FAUSTO — Padrón: [112909]
- CINGOLANI CAMILO — Padrón: [112744] 
 
**Fecha:** 2do Cuatrimestre de 2026 

---

## 1. Objetivo y Motivación

En esta sección se describe el propósito general del trabajo y las razones técnicas que motivaron su desarrollo.

El presente trabajo consiste en el diseño e implementación de un analizador de espectro de audio en tiempo real basado en el microcontrolador STM32F103RB. El sistema adquiere una señal de audio analógica por entrada de línea (conector de 3,5 mm), la digitaliza a una frecuencia de muestreo de 32 kHz (cubriendo un ancho de banda útil de 0 Hz a 8 kHz) y calcula su contenido espectral mediante la transformada rápida de Hartley, FHT, implementada en aritmética de punto fijo. Los resultados se agrupan en ocho bandas de frecuencia y se visualizan de manera simultánea en una matriz de LEDs RGB direccionables de 8×8, en un display local LCD I2C (16×2) para ver el modo de funcionamiento y a través de telemetría inalámbrica *Bluetooth Low Energy* (BLE).

La motivación del desarrollo radica en demostrar que es posible ejecutar procesamiento digital de señales (DSP, Digital Signal Processing) determinístico en un microcontrolador de recursos limitados sin unidad de punto flotante (FPU, *Floating-Point Unit*), reemplazando bancos de filtros analógicos fijos o soluciones cerradas por una arquitectura *bare-metal* reconfigurable, de bajo consumo y bajo costo.

---

## 2. Hardware Obligatorio y Adicional

En esta sección se detallan los componentes electrónicos seleccionados para el prototipo final. De acuerdo con los lineamientos de la cátedra, el montaje definitivo se realiza sobre placa perforada soldada tipo shield, prescindiendo por completo de protoboards y cables Dupont.

### 2.1. Hardware obligatorio

- **Placa de desarrollo:** STMicroelectronics NUCLEO-F103RB.
- **Interfaz de entrada del usuario:** un bloque *DIP-Switch* de 4 posiciones para selección de modo de operación y perfil de visualización, un pulsador táctil de confirmación y un potenciómetro lineal de 10 kΩ para el ajuste analógico de ganancia (con capacitor de filtrado de 100 nF).
- **Indicadores locales:** LED integrado LD2 para estado normal y un buzzer activo para alerta sonora.

### 2.2. Hardware adicional

* **Módulo de Comunicación Remota:** Módulo Bluetooth Low Energy HM-10 (interfaz UART a 3,3 V) para telemetría de estado y frecuencia pico.
* **Etapa de Acondicionamiento de Audio:** Conector jack estéreo de 3,5 mm con red sumadora de canales (L+R), acople capacitivo, polarización a 1,65 V, filtro pasabajos anti-aliasing RC de primer orden y diodos *Schottky* de protección hacia 3,3 V y GND.
* **Visualización Espectral:**
  * Matriz LED RGB direccionable WS2812B de 8×8 (alimentada por fuente externa regulada de 5 V / 2 A) para representar las 8 bandas de frecuencia.
  * Circuito integrado SN74AHCT125N como adaptador de nivel lógico unidireccional de 3,3 V a 5 V para la señal de datos.
* **Pantalla Local:** Display LCD alfanumérico de 16×2 caracteres con módulo adaptador I2C (PCF8574) para visualizar el modo activo, menús de configuración y avisos de saturación.

---

## 3. Programación Obligatoria y Adicional

El firmware del sistema se desarrolló bajo el paradigma **Bare Metal Event-Triggered**, con código estrictamente no bloqueante estructurado modularmente bajo el patrón *Escrutar–Procesar–Actuar*:

**Programación Obligatoria:**
-   **Máquinas de Estados Finitos (FSM):** Arquitectura principal del programa (`task_system`) dividida en estados bien definidos (`NORMAL`, `SET_UP`, `FALLA`) para coordinar el procesamiento espectral y el control de los actuadores sin bloqueos, complementada por FSMs dedicadas para el antirrebote de entradas y control de periféricos.
-   **GPIO:** Configuración y manejo de entradas digitales (pulsador y DIP-Switches con antirrebote por software) y salidas digitales (LED integrado LD2 y buzzer activo).
-   **Soft RTC (SysTick) y Bajo Consumo:** Base de tiempos del sistema a partir de interrupciones del `SysTick` cada 1 ms para la temporización de tareas no bloqueantes, ingresando al modo *Sleep* (`__WFI()`) al finalizar cada ciclo del Super-Loop.
-   **Instrumentación de Tiempos (DWT):** Medición de los tiempos de ejecución (*WCET*, *BCET* y *LET*) mediante el contador de ciclos del núcleo ARM para verificar el cumplimiento del presupuesto temporal de 1 ms.

**Programación Adicional:**
-   **ADC con Timer y DMA:** Muestreo continuo de la señal de audio a 32 kHz disparado por `TIM3`, utilizando `DMA1` en modo circular con doble buffer para transferir bloques de 256 muestras sin intervención de la CPU.
-   **Procesamiento Digital de Señales (FHT):** Cálculo del espectro mediante una Transformada Rápida de Hartley de 256 puntos en punto fijo (`int16_t`) y estimación de magnitudes con el algoritmo Alpha Max Beta Min, ejecutado de forma escalonada para no superar 1 ms por ciclo.
-   **PWM con DMA (TIM1):** Generación no bloqueante de la señal de control para la matriz de LEDs RGB WS2812B mediante el temporizador `TIM1` asistido por DMA.
-   **I2C con DMA:** Comunicación no bloqueante con el display LCD 16×2 (mediante el expansor I2C PCF8574 en modo de 4 bits) para la actualización de los menús y el estado del sistema.
-   **USART1 con DMA:** Protocolo serie asíncrono utilizado para transmitir telemetría (estado operativo y frecuencia pico) hacia el módulo Bluetooth HM-10.
-   **Memoria Flash Interna:** Almacenamiento no volátil de la configuración del usuario (ganancia y perfil de visualización) al confirmar cambios en el modo `SET_UP`.
---  

## 4. Descripción del Comportamiento y *Statechart*

En esta sección se detalla la lógica de operación del analizador de espectro. El comportamiento global se divide en tres estados principales coordinados por `task_system`:

1. **Modo `NORMAL`:** el sistema adquiere la señal de audio de forma continua, ejecuta la FHT, aplica el escalado logarítmico en ocho bandas y actualiza la matriz WS2812B, el display LCD (mostrando el modo activo y la frecuencia pico) y la telemetría por BLE. Si se detecta saturación sostenida (clipping) en la entrada del ADC o una condición de error interno, transiciona al modo `FALLA`.
2. **Modo `SET_UP`:** al accionar el *DIP-Switch* `DIP_SW0`, el equipo pausa la representación espectral normal y habilita un menú de configuración en la pantalla LCD. El usuario ajusta la ganancia mediante el potenciómetro (`ADC2`) y el perfil de visualización mediante los DIP-Switches `DIP_SW1` y `DIP_SW2`. Al presionar el botón de confirmación (`BTN_OK`), los parámetros se guardan en memoria Flash interna y el sistema retorna a `NORMAL` al desactivar `DIP_SW0`.
3. **Modo `FALLA`:** ante una condición de saturación (clipping) en la entrada del ADC, el sistema detiene la visualización normal del espectro, activa el buzzer de alerta y muestra un aviso de saturación en el display LCD (reportando también el estado vía BLE). El retorno automático al modo NORMAL se produce cuando la señal vuelve dentro del rango admisible del ADC, o bien transiciona al modo SET_UP si el usuario acciona DIP_SW0.

En la figura 1 se presenta el diagrama de estados (*Statechart*) correspondiente a la tarea principal del sistema.

```mermaid
stateDiagram-v2
    [*] --> MODO_NORMAL : Power ON / app_init(), cargar_flash()

    state MODO_NORMAL {
        [*] --> ADQUISICION_ACTIVA
        ADQUISICION_ACTIVA : ADQUISICION_ACTIVA
        ADQUISICION_ACTIVA : entry / put_actuator_status_led(RUN, true)
        ADQUISICION_ACTIVA : entry / put_actuator_buzzer(false)
        ADQUISICION_ACTIVA : do / Muestreo continuo por DMA (mientras se llena el buffer, CPU en __WFI__)

        PROCESAR_FHT : PROCESAR_FHT
        PROCESAR_FHT : do / Ejecutar FHT 256 pts + Alpha Max Beta Min

        ACTUALIZAR_SALIDAS : ACTUALIZAR_SALIDAS
        ACTUALIZAR_SALIDAS : entry / put_actuator_matrix(ESPECTRO)
        ACTUALIZAR_SALIDAS : entry / put_actuator_lcd(MODO_NORMAL)
        ACTUALIZAR_SALIDAS : entry / put_actuator_bt(TELEMETRIA_ON)

        ADQUISICION_ACTIVA --> PROCESAR_FHT : EV_DSP_BUF_READY
        PROCESAR_FHT --> ACTUALIZAR_SALIDAS : EV_DSP_DONE
        ACTUALIZAR_SALIDAS --> ADQUISICION_ACTIVA : Tick 1 ms
    }

    state MODO_SET_UP {
        [*] --> EDITAR_PARAMETROS
        EDITAR_PARAMETROS : EDITAR_PARAMETROS
        EDITAR_PARAMETROS : entry / put_actuator_status_led(RUN, false)
        EDITAR_PARAMETROS : entry / put_actuator_matrix(OFF)
        EDITAR_PARAMETROS : entry / put_actuator_lcd(MODO_SETUP)
        EDITAR_PARAMETROS : do / Leer ADC2 (ganancia) y DIP_SW1..2

        GUARDAR_FLASH : GUARDAR_FLASH
        GUARDAR_FLASH : entry / pausar_tim3_adc()
        GUARDAR_FLASH : do / escribir_config_flash()
        GUARDAR_FLASH : exit / reanudar_tim3_adc()
        GUARDAR_FLASH : exit / put_actuator_lcd(GUARDADO_OK)

        EDITAR_PARAMETROS --> GUARDAR_FLASH : EV_SYS_BTN_OK_DOWN
        GUARDAR_FLASH --> EDITAR_PARAMETROS : EV_FLASH_OK
    }

    state MODO_FALLA {
        [*] --> ALERTA_SATURACION
        ALERTA_SATURACION : ALERTA_SATURACION
        ALERTA_SATURACION : entry / put_actuator_status_led(RUN, false)
        ALERTA_SATURACION : entry / put_actuator_buzzer(true)
        ALERTA_SATURACION : entry / put_actuator_matrix(OFF)
        ALERTA_SATURACION : entry / put_actuator_lcd(MODO_FALLA)
        ALERTA_SATURACION : entry / put_actuator_bt(ALERTA_FALLA)
        ALERTA_SATURACION : do / Monitorear nivel de entrada ADC1
        ALERTA_SATURACION : exit / put_actuator_buzzer(false)
    }

    MODO_NORMAL --> MODO_SET_UP : EV_SYS_DP0_PRESSED
    MODO_SET_UP --> MODO_NORMAL : EV_SYS_DP0_NOT_PRESSED / aplicar_nueva_config()

    MODO_NORMAL --> MODO_FALLA : EV_SYS_CLIPPING_CRITICO
    MODO_FALLA --> MODO_NORMAL : EV_SYS_SENAL_EN_RANGO
    MODO_FALLA --> MODO_SET_UP : EV_SYS_DP0_PRESSED
```

*Figura 1: Diagrama de estados (Statechart) de la máquina de estados principal (`task_system`).*

---

## 5. Pruebas de Integración

En esta sección se detalla la prueba de integración final, validando el correcto funcionamiento en conjunto de todos los módulos del firmware y periféricos del hardware según los casos de uso definidos (visualización del espectro en modo `NORMAL`, ajuste y guardado de ganancia en modo `SET_UP`, y detección de saturación en modo `FALLA`).

**Link al Video:**
[A COMPLETAR: enlace al video de demostración acá]

## 6. Esquema Eléctrico y Vistas de Cableado

A continuación se presenta el conexionado final de los componentes. El detalle completo de pines y cableado físico se encuentra en conexiones.md que se encuentra en este mismo repositorio.

**Esquema Eléctrico:**
[A COMPLETAR: Pegar captura del esquema eléctrico]

**Vista de Cableado (Prototipo Físico):**
[A COMPLETAR: Pegar foto del conexionado final de la placa acá]
---

## 7. *Console & Build Analyzer*

En esta sección se informa la ocupación de memoria del *firmware* compilado en STM32CubeIDE, discriminada por secciones de código y datos.

En la figura 4 se observa la salida de consola de compilación y el análisis de uso de memoria Flash y SRAM obtenido mediante *Build Analyzer*.

![Build Analyzer](img/build_analyzer.png)

*Figura 4: [A COMPLETAR: insertar captura de pantalla de Console y Build Analyzer en STM32CubeIDE].*

Los valores de ocupación resultantes se resumen a continuación:

- **Sección `text` (código y constantes en Flash):** [A COMPLETAR] bytes.
- **Sección `data` (variables globales/estáticas inicializadas):** [A COMPLETAR] bytes.
- **Sección `bss` (variables globales/estáticas no inicializadas):** [A COMPLETAR] bytes.
- **Uso total de memoria FLASH:** [A COMPLETAR] KB / 128 KB ([A COMPLETAR] %).
- **Uso total de memoria RAM:** [A COMPLETAR] KB / 20 KB ([A COMPLETAR] %).

---

## 8. Medición de Tiempos (*WCET*)

Se han analizado las tareas y rutinas principales en el peor de los casos (Worst-Case Execution Time) para garantizar el cumplimiento de los requerimientos de tiempo real de la arquitectura (cada vuelta del super-loop debe demorar menos de 1 ms).

| Tarea / Función | Tiempo de ejecución (WCET) |
| :--- | :--- |
| `task_sensor_update()` | [A COMPLETAR: Tiempo en µs] |
| `task_dsp_update()` | [A COMPLETAR: Tiempo en µs] |
| `task_system_update()` | [A COMPLETAR: Tiempo en µs] |
| `task_matrix_update()` | [A COMPLETAR: Tiempo en µs] |
| `task_lcd_update()` | [A COMPLETAR: Tiempo en µs] |
| `task_bt_update()` | [A COMPLETAR: Tiempo en µs] |
| `task_actuator_update()` | [A COMPLETAR: Tiempo en µs] |



Nombres generales a definir exactamente lo necesario cuando se defina el app.c en mayor profundidad
---

## 9. Factor de Uso ($U$)

En esta sección se calcula el factor de utilización de la CPU a partir de los valores de *WCET* ($C_i$) y los períodos efectivos ($T_i$) registrados en la tabla 3, empleando la ecuación de utilización para sistemas de tiempo real:

$$U = \sum_{i=1}^{n} \frac{C_i}{T_i}$$

Reemplazando los valores experimentales medidos en la expresión anterior se obtiene:

$$U = \text{[A COMPLETAR: desarrollo numérico]} = \text{[A COMPLETAR]} \ \%$$

[A COMPLETAR: breve análisis interpretando el margen de tiempo libre disponible para que el microcontrolador permanezca en modo Sleep.]

---

## 10. Medición de Consumo

El sistema utiliza 3,3 V para el microcontrolador y 5 V para los periféricos y la matriz LED, e ingresa en modo de bajo consumo (Sleep Mode con `__WFI()`) al finalizar cada ciclo del Super-Loop.

| Condición de Alimentación | Modo de Trabajo | Consumo Medido (mA) | Observaciones |
| :--- | :--- | :--- | :--- |
| 3.3V (MCU) | Normal (Sin bajo consumo) | [A COMPLETAR] | CPU activa ejecutando el Super-Loop, ADC y FHT. |
| 3.3V (MCU) | Sleep (Bajo consumo) | [A COMPLETAR] | CPU en Sleep (`__WFI()`), esperando interrupciones. |
| 5V (Matriz LED) | Normal (Activo) | [A COMPLETAR] | Matriz WS2812B mostrando las 8 bandas de frecuencia. |
| 5V (Matriz LED) | SET_UP (Reposo) | [A COMPLETAR] | Matriz WS2812B apagada durante la configuración. |

[A COMPLETAR: Pegar capturas del osciloscopio o fotos del miliamperímetro acá]

## 11. Bibliografía
