################################################################################
# MRS Version: 2.4.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User/uart/uart.c \
../User/uart/uart_irq.c 

C_DEPS += \
./User/uart/uart.d \
./User/uart/uart_irq.d 

OBJS += \
./User/uart/uart.o \
./User/uart/uart_irq.o 

DIR_OBJS += \
./User/uart/*.o \

DIR_DEPS += \
./User/uart/*.d \

DIR_EXPANDS += \
./User/uart/*.234r.expand \


# Each subdirectory must supply rules for building sources it contributes
User/uart/%.o: ../User/uart/%.c
	@	riscv-none-embed-gcc -march=rv32ecxw -mabi=ilp32e -msmall-data-limit=0 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -I"y:/WI/CH32/V003/V003A4M_TasmotaRFID/User" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

