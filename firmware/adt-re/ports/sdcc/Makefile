SDCC ?= sdcc
PYTHON ?= python3.13
BUILD ?= build
SRC := ../../src

CPPFLAGS := -DPDX_TARGET_SDCC -I$(SRC)
CFLAGS := -mmcs51 --model-small --stack-auto --std-sdcc11 --opt-code-size
REVIEWED_NAMES := $(notdir $(wildcard $(SRC)/*.c))
REVIEWED_OBJECTS := $(patsubst %.c,$(BUILD)/objects/%.rel,$(REVIEWED_NAMES))
OBJECTS := $(REVIEWED_OBJECTS) $(BUILD)/objects/platform_sdcc.rel

.PHONY: all objects check inventory
all: check inventory

objects: $(OBJECTS)

$(BUILD)/objects:
	mkdir -p $@

$(BUILD)/objects/%.rel: $(SRC)/%.c $(wildcard $(SRC)/*.h) bindings.h | $(BUILD)/objects
	$(SDCC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BUILD)/objects/platform_sdcc.rel: platform_sdcc.c bindings.h $(SRC)/platform.h | $(BUILD)/objects
	$(SDCC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

check: objects
	$(PYTHON) verify_port.py --build-dir $(BUILD)/checks
	$(PYTHON) ../../tools/verify_controller.py

inventory:
	$(PYTHON) ../../tools/check_sdcc_dependencies.py --summary --output $(BUILD)/dependencies.json
