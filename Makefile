\
# Convenience wrapper around qmake for MorseCodeEdApp.
# Override QMAKE if it isn't on your PATH, e.g.:
#   make QMAKE=~/Qt/6.8.0/macos/bin/qmake

PROJECT   := MorseCodeEdApp.pro
BUILD_DIR := build
QMAKE     ?= qmake
APP       := $(BUILD_DIR)/MorseCodeEdApp.app

.PHONY: all build run clean distclean

all: build

build: $(BUILD_DIR)/Makefile
	$(MAKE) -C $(BUILD_DIR)

$(BUILD_DIR)/Makefile: $(PROJECT)
	mkdir -p $(BUILD_DIR)
	cd $(BUILD_DIR) && $(QMAKE) ../$(PROJECT)

run: build
	open $(APP)

clean:
	@if [ -f $(BUILD_DIR)/Makefile ]; then $(MAKE) -C $(BUILD_DIR) clean; fi

distclean:
	rm -rf $(BUILD_DIR)
