################################################################################
# MRS Version: 2.4.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User/spi/spi_soft.c 

C_DEPS += \
./User/spi/spi_soft.d 

OBJS += \
./User/spi/spi_soft.o 

DIR_OBJS += \
./User/spi/*.o \

DIR_DEPS += \
./User/spi/*.d \

DIR_EXPANDS += \
./User/spi/*.234r.expand \


# Each subdirectory must supply rules for building sources it contributes
User/spi/%.o: ../User/spi/%.c
	@	riscv-none-embed-gcc -march=rv32ecxw -mabi=ilp32e -msmall-data-limit=0 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -I"y:/WI/CH32/V003/V003A4M_TasmotaRFID/User" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

