################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Application/User/Core/app.c \
../Application/User/Core/board_stm32.c \
../Application/User/Core/button.c \
../Application/User/Core/dht20.c \
../Application/User/Core/diagnostic.c \
../Application/User/Core/fsm_automatic.c \
../Application/User/Core/fsm_manual.c \
../Application/User/Core/fsm_tuning.c \
../Application/User/Core/global.c \
../Application/User/Core/lcd.c \
C:/Users/DELL/Downloads/Study/CO3009/Core/Src/main.c \
../Application/User/Core/scheduler.c \
../Application/User/Core/software_timer.c \
C:/Users/DELL/Downloads/Study/CO3009/Core/Src/stm32f1xx_hal_msp.c \
C:/Users/DELL/Downloads/Study/CO3009/Core/Src/stm32f1xx_it.c \
../Application/User/Core/syscalls.c \
../Application/User/Core/sysmem.c \
../Application/User/Core/traffic_light.c \
../Application/User/Core/ui.c 

OBJS += \
./Application/User/Core/app.o \
./Application/User/Core/board_stm32.o \
./Application/User/Core/button.o \
./Application/User/Core/dht20.o \
./Application/User/Core/diagnostic.o \
./Application/User/Core/fsm_automatic.o \
./Application/User/Core/fsm_manual.o \
./Application/User/Core/fsm_tuning.o \
./Application/User/Core/global.o \
./Application/User/Core/lcd.o \
./Application/User/Core/main.o \
./Application/User/Core/scheduler.o \
./Application/User/Core/software_timer.o \
./Application/User/Core/stm32f1xx_hal_msp.o \
./Application/User/Core/stm32f1xx_it.o \
./Application/User/Core/syscalls.o \
./Application/User/Core/sysmem.o \
./Application/User/Core/traffic_light.o \
./Application/User/Core/ui.o 

C_DEPS += \
./Application/User/Core/app.d \
./Application/User/Core/board_stm32.d \
./Application/User/Core/button.d \
./Application/User/Core/dht20.d \
./Application/User/Core/diagnostic.d \
./Application/User/Core/fsm_automatic.d \
./Application/User/Core/fsm_manual.d \
./Application/User/Core/fsm_tuning.d \
./Application/User/Core/global.d \
./Application/User/Core/lcd.d \
./Application/User/Core/main.d \
./Application/User/Core/scheduler.d \
./Application/User/Core/software_timer.d \
./Application/User/Core/stm32f1xx_hal_msp.d \
./Application/User/Core/stm32f1xx_it.d \
./Application/User/Core/syscalls.d \
./Application/User/Core/sysmem.d \
./Application/User/Core/traffic_light.d \
./Application/User/Core/ui.d 


# Each subdirectory must supply rules for building sources it contributes
Application/User/Core/%.o Application/User/Core/%.su Application/User/Core/%.cyclo: ../Application/User/Core/%.c Application/User/Core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../../Core/Inc -I../../Drivers/STM32F1xx_HAL_Driver/Inc -I../../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -ftls-model=local-exec -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"
Application/User/Core/main.o: C:/Users/DELL/Downloads/Study/CO3009/Core/Src/main.c Application/User/Core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../../Core/Inc -I../../Drivers/STM32F1xx_HAL_Driver/Inc -I../../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -ftls-model=local-exec -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"
Application/User/Core/stm32f1xx_hal_msp.o: C:/Users/DELL/Downloads/Study/CO3009/Core/Src/stm32f1xx_hal_msp.c Application/User/Core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../../Core/Inc -I../../Drivers/STM32F1xx_HAL_Driver/Inc -I../../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -ftls-model=local-exec -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"
Application/User/Core/stm32f1xx_it.o: C:/Users/DELL/Downloads/Study/CO3009/Core/Src/stm32f1xx_it.c Application/User/Core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../../Core/Inc -I../../Drivers/STM32F1xx_HAL_Driver/Inc -I../../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -ftls-model=local-exec -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Application-2f-User-2f-Core

clean-Application-2f-User-2f-Core:
	-$(RM) ./Application/User/Core/app.cyclo ./Application/User/Core/app.d ./Application/User/Core/app.o ./Application/User/Core/app.su ./Application/User/Core/board_stm32.cyclo ./Application/User/Core/board_stm32.d ./Application/User/Core/board_stm32.o ./Application/User/Core/board_stm32.su ./Application/User/Core/button.cyclo ./Application/User/Core/button.d ./Application/User/Core/button.o ./Application/User/Core/button.su ./Application/User/Core/dht20.cyclo ./Application/User/Core/dht20.d ./Application/User/Core/dht20.o ./Application/User/Core/dht20.su ./Application/User/Core/diagnostic.cyclo ./Application/User/Core/diagnostic.d ./Application/User/Core/diagnostic.o ./Application/User/Core/diagnostic.su ./Application/User/Core/fsm_automatic.cyclo ./Application/User/Core/fsm_automatic.d ./Application/User/Core/fsm_automatic.o ./Application/User/Core/fsm_automatic.su ./Application/User/Core/fsm_manual.cyclo ./Application/User/Core/fsm_manual.d ./Application/User/Core/fsm_manual.o ./Application/User/Core/fsm_manual.su ./Application/User/Core/fsm_tuning.cyclo ./Application/User/Core/fsm_tuning.d ./Application/User/Core/fsm_tuning.o ./Application/User/Core/fsm_tuning.su ./Application/User/Core/global.cyclo ./Application/User/Core/global.d ./Application/User/Core/global.o ./Application/User/Core/global.su ./Application/User/Core/lcd.cyclo ./Application/User/Core/lcd.d ./Application/User/Core/lcd.o ./Application/User/Core/lcd.su ./Application/User/Core/main.cyclo ./Application/User/Core/main.d ./Application/User/Core/main.o ./Application/User/Core/main.su ./Application/User/Core/scheduler.cyclo ./Application/User/Core/scheduler.d ./Application/User/Core/scheduler.o ./Application/User/Core/scheduler.su ./Application/User/Core/software_timer.cyclo ./Application/User/Core/software_timer.d ./Application/User/Core/software_timer.o ./Application/User/Core/software_timer.su ./Application/User/Core/stm32f1xx_hal_msp.cyclo ./Application/User/Core/stm32f1xx_hal_msp.d ./Application/User/Core/stm32f1xx_hal_msp.o ./Application/User/Core/stm32f1xx_hal_msp.su ./Application/User/Core/stm32f1xx_it.cyclo ./Application/User/Core/stm32f1xx_it.d ./Application/User/Core/stm32f1xx_it.o ./Application/User/Core/stm32f1xx_it.su ./Application/User/Core/syscalls.cyclo ./Application/User/Core/syscalls.d ./Application/User/Core/syscalls.o ./Application/User/Core/syscalls.su ./Application/User/Core/sysmem.cyclo ./Application/User/Core/sysmem.d ./Application/User/Core/sysmem.o ./Application/User/Core/sysmem.su ./Application/User/Core/traffic_light.cyclo ./Application/User/Core/traffic_light.d ./Application/User/Core/traffic_light.o ./Application/User/Core/traffic_light.su ./Application/User/Core/ui.cyclo ./Application/User/Core/ui.d ./Application/User/Core/ui.o ./Application/User/Core/ui.su

.PHONY: clean-Application-2f-User-2f-Core

