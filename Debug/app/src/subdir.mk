################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../app/src/app.c \
../app/src/app_callbacks.c \
../app/src/bands.c \
../app/src/bench.c \
../app/src/debounce.c \
../app/src/fht.c \
../app/src/storage.c \
../app/src/task_actuator.c \
../app/src/task_actuator_interface.c \
../app/src/task_bt.c \
../app/src/task_bt_interface.c \
../app/src/task_dsp.c \
../app/src/task_dsp_interface.c \
../app/src/task_lcd.c \
../app/src/task_lcd_interface.c \
../app/src/task_matrix.c \
../app/src/task_matrix_interface.c \
../app/src/task_sensor.c \
../app/src/task_sensor_interface.c \
../app/src/task_system.c \
../app/src/task_system_interface.c 

OBJS += \
./app/src/app.o \
./app/src/app_callbacks.o \
./app/src/bands.o \
./app/src/bench.o \
./app/src/debounce.o \
./app/src/fht.o \
./app/src/storage.o \
./app/src/task_actuator.o \
./app/src/task_actuator_interface.o \
./app/src/task_bt.o \
./app/src/task_bt_interface.o \
./app/src/task_dsp.o \
./app/src/task_dsp_interface.o \
./app/src/task_lcd.o \
./app/src/task_lcd_interface.o \
./app/src/task_matrix.o \
./app/src/task_matrix_interface.o \
./app/src/task_sensor.o \
./app/src/task_sensor_interface.o \
./app/src/task_system.o \
./app/src/task_system_interface.o 

C_DEPS += \
./app/src/app.d \
./app/src/app_callbacks.d \
./app/src/bands.d \
./app/src/bench.d \
./app/src/debounce.d \
./app/src/fht.d \
./app/src/storage.d \
./app/src/task_actuator.d \
./app/src/task_actuator_interface.d \
./app/src/task_bt.d \
./app/src/task_bt_interface.d \
./app/src/task_dsp.d \
./app/src/task_dsp_interface.d \
./app/src/task_lcd.d \
./app/src/task_lcd_interface.d \
./app/src/task_matrix.d \
./app/src/task_matrix_interface.d \
./app/src/task_sensor.d \
./app/src/task_sensor_interface.d \
./app/src/task_system.d \
./app/src/task_system_interface.d 


# Each subdirectory must supply rules for building sources it contributes
app/src/%.o app/src/%.su app/src/%.cyclo: ../app/src/%.c app/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I"C:/Users/maiza/STM32CubeIDE/workspace_1.19.0/AnalizadorEspectro/Drivers/CMSIS/Include" -I"C:/Users/maiza/STM32CubeIDE/workspace_1.19.0/AnalizadorEspectro/app/inc" -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-app-2f-src

clean-app-2f-src:
	-$(RM) ./app/src/app.cyclo ./app/src/app.d ./app/src/app.o ./app/src/app.su ./app/src/app_callbacks.cyclo ./app/src/app_callbacks.d ./app/src/app_callbacks.o ./app/src/app_callbacks.su ./app/src/bands.cyclo ./app/src/bands.d ./app/src/bands.o ./app/src/bands.su ./app/src/bench.cyclo ./app/src/bench.d ./app/src/bench.o ./app/src/bench.su ./app/src/debounce.cyclo ./app/src/debounce.d ./app/src/debounce.o ./app/src/debounce.su ./app/src/fht.cyclo ./app/src/fht.d ./app/src/fht.o ./app/src/fht.su ./app/src/storage.cyclo ./app/src/storage.d ./app/src/storage.o ./app/src/storage.su ./app/src/task_actuator.cyclo ./app/src/task_actuator.d ./app/src/task_actuator.o ./app/src/task_actuator.su ./app/src/task_actuator_interface.cyclo ./app/src/task_actuator_interface.d ./app/src/task_actuator_interface.o ./app/src/task_actuator_interface.su ./app/src/task_bt.cyclo ./app/src/task_bt.d ./app/src/task_bt.o ./app/src/task_bt.su ./app/src/task_bt_interface.cyclo ./app/src/task_bt_interface.d ./app/src/task_bt_interface.o ./app/src/task_bt_interface.su ./app/src/task_dsp.cyclo ./app/src/task_dsp.d ./app/src/task_dsp.o ./app/src/task_dsp.su ./app/src/task_dsp_interface.cyclo ./app/src/task_dsp_interface.d ./app/src/task_dsp_interface.o ./app/src/task_dsp_interface.su ./app/src/task_lcd.cyclo ./app/src/task_lcd.d ./app/src/task_lcd.o ./app/src/task_lcd.su ./app/src/task_lcd_interface.cyclo ./app/src/task_lcd_interface.d ./app/src/task_lcd_interface.o ./app/src/task_lcd_interface.su ./app/src/task_matrix.cyclo ./app/src/task_matrix.d ./app/src/task_matrix.o ./app/src/task_matrix.su ./app/src/task_matrix_interface.cyclo ./app/src/task_matrix_interface.d ./app/src/task_matrix_interface.o ./app/src/task_matrix_interface.su ./app/src/task_sensor.cyclo ./app/src/task_sensor.d ./app/src/task_sensor.o ./app/src/task_sensor.su ./app/src/task_sensor_interface.cyclo ./app/src/task_sensor_interface.d ./app/src/task_sensor_interface.o ./app/src/task_sensor_interface.su ./app/src/task_system.cyclo ./app/src/task_system.d ./app/src/task_system.o ./app/src/task_system.su ./app/src/task_system_interface.cyclo ./app/src/task_system_interface.d ./app/src/task_system_interface.o ./app/src/task_system_interface.su

.PHONY: clean-app-2f-src

