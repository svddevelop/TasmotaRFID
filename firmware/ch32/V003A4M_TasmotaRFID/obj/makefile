################################################################################
# MRS Version: 2.4.0
# Automatically-generated file. Do not edit!
################################################################################
-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include User/uart/subdir.mk
-include User/spi/subdir.mk
-include User/rfid/subdir.mk
-include User/cmd/subdir.mk
-include User/SYS/subdir.mk
-include User/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(ASM_UPPER_DEPS)),)
-include $(ASM_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH += \
V003A4M_TasmotaRFID.hex \

SECONDARY_LIST += \
V003A4M_TasmotaRFID.lst \

SECONDARY_SIZE += \
V003A4M_TasmotaRFID.siz \


# All Target
all: 
	$(MAKE) --no-print-directory main-build 

main-build: V003A4M_TasmotaRFID.elf secondary-outputs

# Tool invocations
V003A4M_TasmotaRFID.elf: $(OBJS) $(USER_OBJS_ESCAPE)
	@	riscv-none-embed-gcc -march=rv32ecxw -mabi=ilp32e -msmall-data-limit=0 -msave-restore -fmax-errors=20 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized -g -T "y:\WI\CH32\V003\V003A4M_TasmotaRFID\Ld\Link.ld" -nostartfiles -Xlinker --gc-sections -Wl,-Map,"V003A4M_TasmotaRFID.map" --specs=nano.specs --specs=nosys.specs -o "V003A4M_TasmotaRFID.elf" $(OBJS) $(LIBS) -lprintf
V003A4M_TasmotaRFID.hex: V003A4M_TasmotaRFID.elf
	@	riscv-none-embed-objcopy -O ihex "V003A4M_TasmotaRFID.elf" "V003A4M_TasmotaRFID.hex"
V003A4M_TasmotaRFID.lst: V003A4M_TasmotaRFID.elf
	@	riscv-none-embed-objdump --all-headers --demangle --disassemble -M xw "V003A4M_TasmotaRFID.elf" > "V003A4M_TasmotaRFID.lst"
V003A4M_TasmotaRFID.siz: V003A4M_TasmotaRFID.elf
	riscv-none-embed-size --format=berkeley "V003A4M_TasmotaRFID.elf"

# Other Targets
clean:
	-$(RM) $(DIR_OBJS) $(SECONDARY_FLASH)$(SECONDARY_LIST)$(SECONDARY_SIZE) V003A4M_TasmotaRFID.elf
	-$(RM) $(DIR_EXPANDS) $(CALLGRAPH_DOT)
	-$(RM) $(DIR_DEPS)
secondary-outputs: $(SECONDARY_FLASH) $(SECONDARY_LIST) $(SECONDARY_SIZE)

.PHONY: all clean dependents

-include ../makefile.targets