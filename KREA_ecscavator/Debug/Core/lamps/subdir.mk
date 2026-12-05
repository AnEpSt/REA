################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/lamps/lights.c 

OBJS += \
./Core/lamps/lights.o 

C_DEPS += \
./Core/lamps/lights.d 


# Each subdirectory must supply rules for building sources it contributes
Core/lamps/%.o Core/lamps/%.su Core/lamps/%.cyclo: ../Core/lamps/%.c Core/lamps/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32L151xC -c -I../Core/Inc -I../Drivers/STM32L1xx_HAL_Driver/Inc -I../Drivers/STM32L1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32L1xx/Include -I../Drivers/CMSIS/Include -I../Core/Exchange -I../Core/HC-05 -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-lamps

clean-Core-2f-lamps:
	-$(RM) ./Core/lamps/lights.cyclo ./Core/lamps/lights.d ./Core/lamps/lights.o ./Core/lamps/lights.su

.PHONY: clean-Core-2f-lamps

