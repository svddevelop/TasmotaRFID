################################################################################
# MRS Version: 2.4.0
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User/cmd/cdc_cmd.c 

C_DEPS += \
./User/cmd/cdc_cmd.d 

OBJS += \
./User/cmd/cdc_cmd.o 

DIR_OBJS += \
./User/cmd/*.o \

DIR_DEPS += \
./User/cmd/*.d \

DIR_EXPANDS += \
./User/cmd/*.234r.expand \


# Each subdirectory must supply rules for building sources it contributes
User/cmd/%.o: ../User/cmd/%.c
	@	riscv-none-embed-gcc -march=rv32ecxw -mabi=ilp32e -msmall-data-limit=0 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -I"y:/WI/CH32/V003/V003A4M_TasmotaRFID/User" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"

