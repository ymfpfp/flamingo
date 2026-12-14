SDCC = sdcc
MAKEBIN = makebin
PYTHON = python3
BUILD = build
TARGET = $(BUILD)/uart-smoke
POWER_BUILD = build-power-probe
POWER_TARGET = $(POWER_BUILD)/power-probe

CFLAGS = -mmcs51 --model-small --std-sdcc11 --opt-code-size
CFLAGS += --code-loc 0x0000 --code-size 0x8000 --iram-size 0x100

.PHONY: all power-probe
all: $(TARGET)-wrapped.bin
power-probe: $(POWER_TARGET)-wrapped.bin

$(BUILD):
	mkdir -p $@

$(TARGET).ihx: main.c | $(BUILD)
	$(SDCC) $(CFLAGS) $< -o $@

$(TARGET).bin: $(TARGET).ihx
	$(MAKEBIN) -p $< $@

$(TARGET)-wrapped.bin: $(TARGET).bin pack_image.py
	$(PYTHON) pack_image.py --body $< --output $@ --manifest $(BUILD)/manifest.json

$(POWER_BUILD):
	mkdir -p $@

$(POWER_TARGET).ihx: power_probe.c | $(POWER_BUILD)
	$(SDCC) $(CFLAGS) $< -o $@

$(POWER_TARGET).bin: $(POWER_TARGET).ihx
	$(MAKEBIN) -p $< $@

$(POWER_TARGET)-wrapped.bin: $(POWER_TARGET).bin pack_image.py
	$(PYTHON) pack_image.py --profile power-probe --body $< --output $@ --manifest $(POWER_BUILD)/manifest.json
