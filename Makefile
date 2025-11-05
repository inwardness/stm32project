# Toolchain
CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE = arm-none-eabi-size

# Project
PROJECT_NAME = main
MCU = cortex-m4

# Paths
BUILD_DIR = build
SRC_DIR = src
INC_DIR = inc
DRIVERS_DIR = drivers
LD_SCRIPT = ld_scripts/STM32F401CEUx_FLASH.ld

# Source files
SRCS = \
	$(SRC_DIR)/main.c \
	system_stm32f4xx.c \
	startup_stm32f401xe.s

# Include paths
INC_DIRS = \
	-I$(INC_DIR) \
	-I$(DRIVERS_DIR)/CMSIS/Core/Include \
	-I$(DRIVERS_DIR)/CMSIS/Device/ST/STM32F4xx/Include \
	-I$(DRIVERS_DIR)/CMSIS/Include

# Compiler flags
CFLAGS = -mcpu=$(MCU) -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16
CFLAGS += -O0 -g3 -Wall -fdata-sections -ffunction-sections
CFLAGS += -DSTM32F401xE
CFLAGS += $(INC_DIRS)

# Linker flags
LDFLAGS = -mcpu=$(MCU) -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16
LDFLAGS += -specs=nano.specs -specs=nosys.specs
LDFLAGS += -T$(LD_SCRIPT) -Wl,--gc-sections -Wl,-Map=$(BUILD_DIR)/$(PROJECT_NAME).map

# File names
ELF_FILE = $(BUILD_DIR)/$(PROJECT_NAME).elf
BIN_FILE = $(BUILD_DIR)/$(PROJECT_NAME).bin
HEX_FILE = $(BUILD_DIR)/$(PROJECT_NAME).hex

# Object files
OBJS = $(SRCS:%.c=$(BUILD_DIR)/%.o)
OBJS := $(OBJS:%.s=$(BUILD_DIR)/%.o)

# Default target - build everything
all: $(BIN_FILE) $(HEX_FILE)

# Create build directory
$(BUILD_DIR):
	mkdir -p $@

# Compile C files
$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	@echo "CC  $<"
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@

# Compile assembly files  
$(BUILD_DIR)/%.o: %.s | $(BUILD_DIR)
	@echo "AS  $<"
	@mkdir -p $(dir $@)
	@$(CC) -x assembler-with-cpp -c $< -o $@

# Link ELF file
$(ELF_FILE): $(OBJS)
	@echo "Linking $@"
	@$(CC) $(OBJS) $(LDFLAGS) -o $@
	@echo "=== ELF created ==="
	@$(SIZE) $@

# Create BIN from ELF
$(BIN_FILE): $(ELF_FILE)
	@$(OBJCOPY) -O binary $< $@
	@echo "BIN: $@"

# Create HEX from ELF
$(HEX_FILE): $(ELF_FILE)
	@$(OBJCOPY) -O ihex $< $@
	@echo "HEX: $@"

# Individual targets
elf: $(ELF_FILE)
bin: $(BIN_FILE)
hex: $(HEX_FILE)

# Flash targets
flash: $(BIN_FILE)
	@echo "Flashing BIN..."
	st-flash write $< 0x08000000

flash-elf: $(ELF_FILE)
	@echo "Flashing ELF..."
	st-flash write $< 0x08000000

# Debug
debug: $(ELF_FILE)
	@echo "Starting debug session..."
	arm-none-eabi-gdb $<

# Clean
clean:
	rm -rf $(BUILD_DIR)

# Info
info:
	@echo "=== Project Info ==="
	@echo "Project: $(PROJECT_NAME)"
	@echo "MCU: $(MCU)"
	@echo "Build dir: $(BUILD_DIR)"
	@echo "Sources: $(words $(SRCS)) files"
	@echo "Outputs:"
	@echo "  ELF: $(ELF_FILE)"
	@echo "  BIN: $(BIN_FILE)"
	@echo "  HEX: $(HEX_FILE)"

# Show size information
size: $(ELF_FILE)
	@echo "=== Size information ==="
	@$(SIZE) $@

.PHONY: all elf bin hex flash flash-elf debug clean info size