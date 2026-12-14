# Buffered UART Pico receiver

This receiver removes a character-loss path in the local Pico UART bridge source.
The original receive handler discards bytes while the USB core holds its buffer mutex.
The original source also disables the hardware UART FIFO.
Those conditions can explain the missing characters in the saved PD trace.
The exact firmware installed on the old receiver remains unverified.

This build enables the hardware FIFO and adds a 16 KiB receive ring per UART.
The receive interrupt never waits for a USB mutex.
The USB consumer removes only the bytes that TinyUSB accepts.
A full receive ring can still discard bytes if the host stops reading.
The compiled receive handler uses native loads, stores, and memory barriers.
It calls no atomic library or mutex function.

The UF2 targets a standard RP2040 Raspberry Pi Pico.
The hardware pin mapping stays the same:

| USB interface | UART | Pico TX | Pico RX |
| --- | --- | --- | --- |
| First CDC port | UART0 | GP16 | GP17 |
| Second CDC port | UART1 | GP4 | GP5 |

The USB product name is `Pico UART buffered`.
The USB port names can change after installation.

## Install the receiver

This procedure replaces the UART Pico firmware.
Flamingo keeps trace firmware 28.

1. Disconnect Flamingo power and its USB cable.
2. Disconnect the UART Pico signal wires from Flamingo.
3. Unplug the SPI Pico USB cable.
4. Hold BOOTSEL on the UART Pico while you connect its USB cable to the Mac.
5. Release BOOTSEL after the `RPI-RP2` drive appears.
6. Copy the prepared UF2:

```sh
cp /Users/jc/Programming/flamingo/firmware/uart-bridge/build/uart_bridge.uf2 /Volumes/RPI-RP2/
```

The Pico reboots automatically, and the drive disappears.
The UF2 SHA-256 is `6958db90cd3f339cae9f79a9b645db7502a7ed2481682a72953e2d133f179ace`.
The build manifest records the source, SDK, pin mapping, and artifact hashes.

## Repeat the PD trace

1. Connect Flamingo UART TX to Pico GP17/RX.
2. Connect common GND.
3. Keep Pico GP16/TX and power outputs disconnected from Flamingo.
4. Make sure that the SPI signal wires and board reset jumper are disconnected.
5. Close other serial readers.
6. Use the UART0 CDC port in this command:

```sh
uv run /Users/jc/Programming/flamingo/firmware/capture_pdx_pd_trace.py \
  --port /dev/cu.usbmodem101 \
  --seconds 60 \
  --out-dir /Users/jc/Programming/flamingo/firmware/uart-captures/pd-trace-2
```

7. After `UART open. Cold-boot Flamingo now.`, restore board power.
8. Connect Flamingo USB to the Mac.

Use the current UART Pico port if its name differs from the example.
The capture starts at 921600 baud, 8N1.
It writes raw bytes before it decodes any records.
An intact CRC-protected trace is the hardware acceptance test for this change.
The receiver build does not establish the physical USB4 connection mode.

## Build and tests

This project derives from Noltari's MIT-licensed `pico-uart-bridge` at commit `4ac734f550b17938d2e8c4d1da2ac844eb7c81e9`.
The original copyright notices and license remain in this directory.
The SDK stays in the existing clone and receives no edits.
This offline build uses SDK 2.2.0 and its existing picotool installation:

```sh
cmake -S /Users/jc/Programming/flamingo/firmware/uart-bridge \
  -B /Users/jc/Programming/flamingo/firmware/uart-bridge/build \
  -G Ninja -DPICO_BOARD=pico -DCMAKE_BUILD_TYPE=Release \
  -DPICO_SDK_PATH=/Users/jc/Programming/clones/pico-uart-bridge/pico-sdk \
  -Dpicotool_DIR=/Users/jc/Programming/clones/pico-uart-bridge/build/pico/_deps/picotool \
  -DFETCHCONTENT_FULLY_DISCONNECTED=ON
cmake --build /Users/jc/Programming/flamingo/firmware/uart-bridge/build --parallel 8
python3.13 -m unittest discover -s /Users/jc/Programming/flamingo/firmware/uart-bridge -p 'test_rx_ring.py'
```

The host tests cover capacity, overflow accounting, counter wrap, and partial USB acceptance.
The concurrent test transfers 1,000,000 ordered bytes through the ring.
These tests do not measure physical UART errors or Pico USB throughput.
