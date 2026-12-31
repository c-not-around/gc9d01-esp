# Win shell crutch
SHELL       := cmd.exe

# Service consts
EMPTY       :=
SPACE       := $(EMPTY) $(EMPTY)
TMS_FORMAT  := "m\m\ ss\.f\s"

# Utils
SERLS       := serls.exe
WEB_MAKE    := wbmk.exe
TIMEMEASURE := tms.exe
PYTHON      := D:\Portable\Programming\Python313\python.exe

# Arduino paths
ARDUINO_DIR := D:\Portable\Programming\Arduino2
ARDUINO_CLI := "$(ARDUINO_DIR)\resources\app\lib\backend\resources\arduino-cli.exe"
CLI_CONFIG  := "$(ARDUINO_DIR)\portable\arduino-cli.yaml"
ARDUINO2    := $(ARDUINO_CLI) --config-file $(CLI_CONFIG)
PLUGIN_PATH := $(ARDUINO_DIR)\portable\packages\esp32\tools
MK_LITTLEFS := "$(PLUGIN_PATH)\mklittlefs\3.0.0-gnu12-dc7f933\mklittlefs.exe"
ESP_TOOL    := "$(PLUGIN_PATH)\esptool_py\4.9.dev3\esptool.exe"

# Project paths
PROJECT     =
CURRENT_DIR := $(subst /,\,$(CURDIR))
LIBS_DIR    := $(CURRENT_DIR)\libraries
SOURCE_DIR  := $(CURRENT_DIR)\example
BUILD_DIR   := $(CURRENT_DIR)\build
LFS_DATA    := $(CURRENT_DIR)\lfs_data
LFS_IMAGE   := $(CURRENT_DIR)\lfs_image.bin

# Compile Settings
BAUD        := 115200
BOARD       := esp32:esp32:esp32
# Options
OPTIONS     := UploadSpeed=921600, \
			   CPUFreq=240, \
			   FlashFreq=80, \
			   FlashMode=qio, \
			   FlashSize=4M, \
			   PartitionScheme=no_ota, \
			   DebugLevel=none, \
			   PSRAM=disabled, \
			   LoopCore=1, \
			   EventsCore=1, \
			   EraseFlash=none, \
			   JTAGAdapter=default, \
			   ZigbeeMode=default
FQBN        := --fqbn $(BOARD):$(subst $(SPACE),,$(OPTIONS))
LIB_FLAGS   := --libraries "$(LIBS_DIR)"

# LittleFs Upload Settings
MK_PARAMS   := -p 256 \
			   -b 4096 \
			   -s 1966080
TOOL_PARAMS := --chip esp32 \
			   --baud 921600 \
			   --before default_reset \
			   --after hard_reset write_flash \
			   -z \
			   --flash_mode dio \
			   --flash_freq 80m \
			   --flash_size detect 2162688

BUILD_START := $(shell $(TIMEMEASURE))


build-esp:
	@echo "=========== BUILD ==========="
	@cmd /c if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	$(ARDUINO2) compile $(FQBN) $(LIB_FLAGS) --build-path "$(BUILD_DIR)" --verbose --jobs 0 $(SOURCE_DIR)

tms:
	@echo build completed in $(shell $(TIMEMEASURE) $(BUILD_START) $(TMS_FORMAT))

build: build-esp tms

upload:
	@echo "=========== UPLOAD ==========="
	@for /f "delims=" %%p in ('$(SERLS)') do @( \
		$(ARDUINO2) upload -p %%p $(FQBN) --input-dir "$(BUILD_DIR)" $(SOURCE_DIR) && \
		$(SERLS) "OPEN="%%p \
	)

clean:
	@echo "=========== CLEAN ==========="
	rm -rf "$(BUILD_DIR)"

all: compile upload

build-db:
	@echo "=========== COMPILE DB ==========="
	@cmd /c if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	$(ARDUINO2) compile $(FQBN) $(LIB_FLAGS) --only-compilation-database --build-path "$(BUILD_DIR)" $(SOURCE_DIR)
	@$(PYTHON) "$(CURRENT_DIR)/compile_commands_builder.py" "$(BUILD_DIR)" "$(SOURCE_DIR)" "$(CURRENT_DIR)"

upload-lfs:
	@echo ======= DATA UPLOAD ======
	rm -f $(LFS_IMAGE)
	@for /f "delims=" %%p in ('$(SERLS)') do @( \
		$(MK_LITTLEFS) -c $(LFS_DATA) $(MK_PARAMS) $(LFS_IMAGE) && \
		$(ESP_TOOL) --port %%p $(TOOL_PARAMS) $(LFS_IMAGE) \
	)

details:
	$(ARDUINO2) board details -b $(BOARD)

.PHONY: build upload clean all build-db upload-lfs details