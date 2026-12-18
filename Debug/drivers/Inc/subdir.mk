################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../drivers/Inc/stm32l452xx_i2c_driver.c 

OBJS += \
./drivers/Inc/stm32l452xx_i2c_driver.o 

C_DEPS += \
./drivers/Inc/stm32l452xx_i2c_driver.d 


# Each subdirectory must supply rules for building sources it contributes
drivers/Inc/%.o drivers/Inc/%.su drivers/Inc/%.cyclo: ../drivers/Inc/%.c drivers/Inc/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DNUCLEO_L452RE_P -DSTM32L452RETxP -DSTM32L4 -DSTM32 -c -I../Inc -I"/home/cdac/CDAC/STM32CubeIDE/stm32l452re-p/stm32l4xx_drivers/drivers/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-drivers-2f-Inc

clean-drivers-2f-Inc:
	-$(RM) ./drivers/Inc/stm32l452xx_i2c_driver.cyclo ./drivers/Inc/stm32l452xx_i2c_driver.d ./drivers/Inc/stm32l452xx_i2c_driver.o ./drivers/Inc/stm32l452xx_i2c_driver.su

.PHONY: clean-drivers-2f-Inc

