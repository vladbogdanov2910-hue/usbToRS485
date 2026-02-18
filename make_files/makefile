#--------------------------------------------------------------------------------------------------
#--------------------------------------------- GCC ------------------------------------------------
#--------------------------------------------------------------------------------------------------
GIT_VERSION := $(shell git describe --abbrev=7 --dirty --always --tags)
GIT_REMOTE := $(shell git config --get remote.origin.url | sed 's/^.*github/github/')
#-include config.mk
TARGET_MCU    := cortex-m3
#OUTPUT_NAME   := MDR_project-$(GIT_VERSION)
OUTPUT_NAME   := MDR_project
FIRMWARE_NAME := mdr_firmware
LSCRIPT       := MDR32F9Qx.ld
VERSION       := _1_0

INCLUDE := \
../CMSIS/MDR32FxQI/CoreSupport/CM3 \
../CMSIS/MDR32FxQI/DeviceSupport/MDR32F9Q2I/inc \
../SPL/MDR32FxQI \
../SPL/MDR32FxQI/inc \
../SPL/MDR32FxQI/inc/USB_Library \
../SPL/MDR32FxQI/inc/IRQ_Handler_Template \
../CMSIS/MDR32FxQI/DeviceSupport/MDR32F9Q2I/startup \
../src \
../src/lib

SOURCE := \
../CMSIS/MDR32FxQI/DeviceSupport/MDR32F9Q2I/startup \
../SPL/MDR32FxQI/src \
../src 

SOURCE_S := \
../CMSIS/MDR32FxQI/DeviceSupport/MDR32F9Q2I/startup/arm 

GCC_DEF := \
-D__NO_SYSTEM_INIT -D__STARTUP_CLEAR_BSS \
-D__STACK_SIZE=4096 -D__START=main \
-DGIT_VERSION="\"$(GIT_VERSION)\"" \
-DGIT_REMOTE="\"$(GIT_REMOTE)\""

OCD_INTERFACE_ := stlink-v2.cfg
OCD_INTERFACE := jlink.cfg
OCD_TARGET    := mdr32f9q2i.cfg

OCD_RESET_CMD := \
-c 'mww 0x4002001C 0x1010' \
-c 'mww 0x40060004 0x00' \
-c 'mww 0x40060000 0xFF' 

REAL_PATH := $(realpath .)

MAP := $(OUTPUT_NAME).map
ELF := $(OUTPUT_NAME).elf
LSS := $(OUTPUT_NAME).lss
HEX := $(FIRMWARE_NAME)$(VERSION).hex
BUILD_DIR := ./build

NIL :=
SPACE := $(NIL) $(NIL)

rwildcard=$(foreach d,$(wildcard $(1:=/*)),$(call rwildcard,$d,$2) $(filter $(subst *,%,$2),$d))
C_SRC := $(call rwildcard, $(SOURCE), *.c)
S_SRC := $(call rwildcard, $(SOURCE_S), *.S)

# Создаём объектные файлы с сохранением структуры каталогов
C_OBJ := $(sort $(patsubst ../%.c,$(BUILD_DIR)/%.o,$(C_SRC)))
S_OBJ := $(sort $(patsubst ../%.S,$(BUILD_DIR)/%.o,$(S_SRC)))

# Убираем возможные дубликаты
C_OBJ := $(sort $(C_OBJ))
S_OBJ := $(sort $(S_OBJ))

# Создаём каталоги для объектных файлов
OBJ_DIRS := $(sort $(dir $(C_OBJ) $(S_OBJ)))

# Проверяем на дубликаты (для отладки)
$(info C_SRC count: $(words $(C_SRC)))
$(info C_OBJ count: $(words $(C_OBJ)))
$(info S_SRC count: $(words $(S_SRC)))
$(info S_OBJ count: $(words $(S_OBJ)))
#--------------------------------------------------------------------------------------------------

GCC_CFLAGS := \
$(addprefix -I, $(INCLUDE)) -mcpu=$(TARGET_MCU) -mthumb -O1 -g \
-ffunction-sections -fdata-sections \
-Wall -Wextra -Wshadow -Wredundant-decls -Wno-unused-parameter \
-Wno-missing-field-initializers -Wno-main \
-pipe $(GCC_DEF)

GCC_LFLAGS := \
-T $(LSCRIPT) \
-ggdb \
--specs=nano.specs \
--specs=nosys.specs \
-Wl,--gc-sections -ffreestanding -nostartfiles \
-Wl,-Map=$(MAP) 

#--------------------------------------------------------------------------------------------------
#===================================== ОСНОВНАЯ СБОРКА ============================================
#--------------------------------------------------------------------------------------------------
# ПЕРВАЯ ЦЕЛЬ - all (по умолчанию)
all: clean_old $(BUILD_DIR) $(HEX)
	@rm -f $(MAP)
	@echo "Building done"

clean_old:
	@echo "Removing old object files from current directory..."
	@rm -f *.o

$(BUILD_DIR):
	@mkdir -p $(OBJ_DIRS)

clean: 
	@echo "Cleaning"
	@rm -rf $(BUILD_DIR) $(ELF) $(LSS) $(HEX) $(MAP)
	@rm -f *.o

# Правило для создания объектных файлов из .c
$(BUILD_DIR)/%.o: ../%.c makefile | $(BUILD_DIR)
	@echo -e "Compile: $@ \t\t $<"
	@arm-none-eabi-gcc $(GCC_CFLAGS) -c -o $@ $<
	
# Правило для создания объектных файлов из .S
$(BUILD_DIR)/%.o: ../%.S makefile | $(BUILD_DIR)
	@echo -e "Compile: $@ \t $<"
	@arm-none-eabi-gcc $(GCC_CFLAGS) -c -o $@ $<

$(ELF): $(C_OBJ) $(S_OBJ)
	@echo -e "Linking: $@"
	@echo "Object files count: $(words $(C_OBJ) $(S_OBJ))"
	@arm-none-eabi-gcc $(GCC_CFLAGS) $(GCC_LFLAGS) $(C_OBJ) $(S_OBJ) -o $(ELF)
	
$(LSS): $(ELF)
	@echo -e "Generate $@"
	@arm-none-eabi-objdump -h -S $(ELF) > $(LSS)

$(HEX): $(ELF) $(LSS)
	@echo 
	@arm-none-eabi-size $<
	@echo -e '\nGenerate firmware: $@'
	@arm-none-eabi-objcopy -O ihex $< $@ 

#--------------------------------------------------------------------------------------------------
#===================================== ТЕСТИРОВАНИЕ ==============================================
#--------------------------------------------------------------------------------------------------
TEST_DIR := ../test
TEST_BUILD_DIR := $(TEST_DIR)/build
UNITY_DIR := $(TEST_DIR)/Unity
SRC_DIR := ../src

# Опции для хостовой компиляции
TEST_CFLAGS := -I$(SRC_DIR) \
               -I$(SRC_DIR)/lib \
               -I$(TEST_DIR) \
               -I$(TEST_DIR)/mocks \
               -I$(UNITY_DIR)/src \
               -I../CMSIS/MDR32FxQI/DeviceSupport/MDR32F9Q2I/inc \
               -I../CMSIS/MDR32FxQI/CoreSupport/CM3 \
			   -I../CMSIS/MDR32FxQI/DeviceSupport/MDR32F9Q2I/startup \
               -I../SPL/MDR32FxQI/inc \
			   -I../SPL/MDR32FxQI \
               -g -O0 -Wall -Wextra \
               -DTEST_MODE
TEST_LIBS := -lm

#---------------------------------------------------------------------
# ПРАВИЛА СОЗДАНИЯ ДИРЕКТОРИЙ
#---------------------------------------------------------------------
$(TEST_BUILD_DIR):
	@echo "Creating test build directories..."
	@mkdir -p $(TEST_BUILD_DIR)
	@mkdir -p $(TEST_BUILD_DIR)/lib
	@mkdir -p $(TEST_BUILD_DIR)/mocks

#---------------------------------------------------------------------
# КОМПИЛЯЦИЯ ОБЩИХ КОМПОНЕНТОВ
#---------------------------------------------------------------------
# Unity
UNITY_SRC := $(UNITY_DIR)/src/unity.c
UNITY_OBJ := $(TEST_BUILD_DIR)/unity.o
$(UNITY_OBJ): $(UNITY_SRC) | $(TEST_BUILD_DIR)
	@echo "Compile Unity: $@"
	@gcc $(TEST_CFLAGS) -c $< -o $@

# Моки
MOCK_SRC := $(wildcard $(TEST_DIR)/mocks/*.c)
MOCK_OBJ := $(patsubst $(TEST_DIR)/mocks/%.c,$(TEST_BUILD_DIR)/%.o,$(MOCK_SRC))
$(TEST_BUILD_DIR)/%.o: $(TEST_DIR)/mocks/%.c | $(TEST_BUILD_DIR)
	@echo "Mock compile: $@"
	@gcc $(TEST_CFLAGS) -c $< -o $@

#---------------------------------------------------------------------
# КОМПИЛЯЦИЯ ТЕСТОВ
#---------------------------------------------------------------------
# Тестовые файлы (без main)
TEST_SRC := $(filter-out $(TEST_DIR)/test_runner.c, $(wildcard $(TEST_DIR)/test_*.c))
TEST_OBJ := $(patsubst $(TEST_DIR)/%.c,$(TEST_BUILD_DIR)/%.o,$(TEST_SRC))

$(TEST_BUILD_DIR)/%.o: $(TEST_DIR)/%.c | $(TEST_BUILD_DIR)
	@echo "Test compile: $@"
	@gcc $(TEST_CFLAGS) -c $< -o $@

# test_runner.c (содержит main)
TEST_RUNNER_SRC := $(TEST_DIR)/test_runner.c
TEST_RUNNER_OBJ := $(TEST_BUILD_DIR)/test_runner.o
$(TEST_RUNNER_OBJ): $(TEST_RUNNER_SRC) | $(TEST_BUILD_DIR)
	@echo "Compile test runner: $@"
	@gcc $(TEST_CFLAGS) -c $< -o $@

#---------------------------------------------------------------------
# ЛИНКОВКА И ЗАПУСК
#---------------------------------------------------------------------
# Линкуем ВСЕ тесты в ОДИН runner
test_runner: $(TEST_RUNNER_OBJ) $(TEST_OBJ) $(TEST_BUILD_DIR)/led.o $(MOCK_OBJ) $(UNITY_OBJ)
	@echo "Linking test runner..."
	@gcc $^ $(TEST_LIBS) -o $(TEST_BUILD_DIR)/$@

# Запуск всех тестов
test: test_runner
	@echo ""
	@echo "🚀 ============ RUNNING ALL TESTS ============"
	@$(TEST_BUILD_DIR)/test_runner
	@echo "🚀 ============ ALL TESTS COMPLETE ============"

# Очистка тестов
test_clean:
	@rm -rf $(TEST_BUILD_DIR)

.PHONY: test test_runner test_clean

#-------------------------------------------------------------------------------------------------
#--------------------------------------------Jlink load ------------------------------------------
#-------------------------------------------------------------------------------------------------
jlink_prog: 	
	@JLinkExe -device K1986BE92QI -CommanderScript  CommandFile.jlink 

#--------------------------------------------------------------------------------------------------
#------------------------------------------- OpenOCD ----------------------------------------------
#--------------------------------------------------------------------------------------------------
OCD_SHUTDOWN := \
-c 'shutdown'

OCD_PROGRAM := \
-c 'init' \
$(OCD_RESET_CMD) \
-c 'reset halt' \
-c 'wait_halt' \
-c 'flash write_image erase $(REAL_PATH)/$(ELF)' \
-c 'flash verify_image $(REAL_PATH)/$(ELF)' \
-c 'reset' \
$(OCD_RESET_CMD)

OCD_ERASE := \
-c 'init' \
-c 'reset halt' \
-c 'flash erase_sector 0 0 31' \
-c 'flash erase_check 0' \
-c 'reset'

OCD_READ := \
-c 'init' \
-c 'reset' \
-c 'halt' \
-c 'flash read_bank 0 test.bin 0 0x20000' \
-c 'reset'

OCD_DBG := \
-c 'bindto 0.0.0.0' \
-c 'debug_level 0' \
$(OCD_PROGRAM) \
-c 'reset halt' 

prog: all
	@openocd -f $(OCD_INTERFACE) -f $(OCD_TARGET) $(OCD_PROGRAM) $(OCD_SHUTDOWN)

erase:
	@openocd -f $(OCD_INTERFACE) -f $(OCD_TARGET) $(OCD_ERASE) $(OCD_SHUTDOWN)
	
read:
	@openocd -f $(OCD_INTERFACE) -f $(OCD_TARGET) $(OCD_READ) $(OCD_SHUTDOWN)

ocd:
	@openocd -f $(OCD_INTERFACE) -f $(OCD_TARGET) $(OCD_DBG) 

#--------------------------------------------------------------------------------------------------
GDB_DBG := \
-ex 'target remote localhost:3333' \
-ex 'break main' \
-ex 'continue' 

debug:
	@openocd -f $(OCD_INTERFACE) -f $(OCD_TARGET) $(OCD_DBG) &
	@arm-none-eabi-gdb $(GDB_DBG) $(ELF)
	@killall openocd
	@echo "\033[33mDebuging closed\033[37m\n"