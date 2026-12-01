################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/HC-05/hc_module.c 

OBJS += \
./Core/HC-05/hc_module.o 

C_DEPS += \
./Core/HC-05/hc_module.d 


# Each subdirectory must supply rules for building sources it contributes
Core/HC-05/%.o Core/HC-05/%.su Core/HC-05/%.cyclo: ../Core/HC-05/%.c Core/HC-05/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32L151xC -c -I../Core/Inc -I../Drivers/STM32L1xx_HAL_Driver/Inc -I../Drivers/STM32L1xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32L1xx/Include -I../Drivers/CMSIS/Include -I../Core/Exchange -I../Core/HC-05 -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-HC-2d-05

clean-Core-2f-HC-2d-05:
	-$(RM) ./Core/HC-05/hc_module.cyclo ./Core/HC-05/hc_module.d ./Core/HC-05/hc_module.o ./Core/HC-05/hc_module.su

.PHONY: clean-Core-2f-HC-2d-05

