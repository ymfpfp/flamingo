# SDCC UART boot test

This image prints `FLAMINGO SDCC UART TEST v2` repeatedly from the PDX UART.
Each repetition starts with `U` and includes four raw UART register values.
Revision two booted and produced a readable banner after the UART wiring correction.
It does not initialize USB, PCIe, NVMe, or slot power.
While this image is installed, the ADT bridge firmware does not run.

The reconstructed [ADT source](../adt-re/src/README.md) is a host model.
It still needs hardware bindings and unrecovered functions before it can replace the bridge firmware.

## Power probe

This separate image reads the presence input and controls the candidate HDDPC output.
It initializes the output OFF once, requests ON once, and holds that state.
A reboot repeats the OFF-to-ON sequence.
The probe does not initialize USB, PCIe, NVMe, or the SPI controller.

In the board trial, the ON request lit the GLOTRENDS adapter LED.
The [write-session manifest](../programming/power-probe-write-1/manifest.json) records the verified image bytes.
The LED establishes a power-path response, not a working PCIe link or disk.

Build the power probe:

```sh
make -C /Users/jc/Programming/flamingo/firmware/uart-smoke power-probe
```

The image is `build-power-probe/power-probe-wrapped.bin`.
Use the same board power and SPI wiring as the previous image writes.
Hold bridge `RST_N` low while the SPI programmer owns the flash bus.
Run:

```sh
uv run /Users/jc/Programming/flamingo/firmware/program_flash.py \
  --port /dev/cu.usbmodem101 \
  --image /Users/jc/Programming/flamingo/firmware/uart-smoke/build-power-probe/power-probe-wrapped.bin \
  --address 0x100 \
  --out-dir /Users/jc/Programming/flamingo/firmware/programming/power-probe-write-1 \
  --unprotect --write
```

Use a new output directory for each attempt.
After the write, prepare the UART receiver:

1. Disconnect board power and USB.
2. Disconnect the SPI programmer signals.
3. Remove the bridge reset jumper.
4. Connect board UART TX to Pico GP17/RX.
5. Connect their grounds.
6. Leave Pico TX and power outputs disconnected.
7. Open the receiver before board startup:

   ```sh
   uv run --no-project --with pyserial==3.5 python -m serial.tools.miniterm \
     /dev/cu.usbmodemYOUR_UART_PICO 921600 --raw
   ```

8. Restore normal board power.

Replace the port placeholder with the UART Pico port from the successful revision-two test.
The receiver uses the same proven 921600 baud, 8N1 configuration, without flow control.

### Read the power snapshots

| Snapshot | Meaning |
| --- | --- |
| `BOOT` | Register values before the probe changes the output registers |
| `OFF` | Values after the single OFF initialization |
| `ON` | Values after the single ON request |
| `HELD` | Repeated values while the probe holds the ON request |

The repeated `BOOT`, `OFF`, and `ON` lines replay saved snapshots.
Only `HELD` reads the current values.
`OFF` should show `C656.5=0`; `ON` and `HELD` should show `C656.5=1`.

| Register field | Interpretation |
| --- | --- |
| `C650`, bit 2 | The board comparison showed LOW with a card inserted and HIGH with the card removed. |
| `C656`, bit 5 | Candidate HDDPC output latch. This bit does not measure the output voltage. |
| `C65B`, bit 5 | Candidate output control. Its physical role has no official register specification. |
| `C62D` | The stock mux operation clears the low five bits, then sets their value to `07`. |

The OFF initialization copies the stock subset at CPU `519F..51B7`:
`C656 &= DF`, `C65B |= 20`, then `C62D = (C62D & E0) | 07`.
The ON request copies the first output branch at CPU `E02E`: `C656 |= 20`, then `C65B |= 20`.
The probe omits the `09A4` software flag, `C65B` bit 3, the second output, and the cleanup wrappers.
The [recovered GPIO source](../adt-re/src/gpio.c) preserves the original operations.

### Measure the slot rails

Use board GND as the voltage reference.
Measure these points while the probe prints `HELD`:

| Point | Expected voltage for an enabled rail |
| --- | --- |
| `C134`, pin 1 | About 12V |
| `C135`, pin 1 | About 3.3V |
| `C136`, pin 1 | About 3.3V |

The register snapshots describe the requested output state.
The voltage measurements show whether the power path responds.

### Verify without hardware

After the build, run:

```sh
python3.13 -m unittest discover -s /Users/jc/Programming/flamingo/firmware/uart-smoke -p 'test_*.py' -v
```

The power tests execute the compiled instructions with simulated registers.
They compare power-register effects against the original PDX instructions across 256 initial states.
They also check saved snapshots, changing presence input, and repeated logs without further power writes.
Only byte-checked software pacing loops are skipped.
The image hash records the SDCC 4.6.0 build used for this review.
These tests do not measure physical pin levels or rail voltages.

## Build

SDCC and `makebin` are already installed on this Mac.
Run:

```sh
make -C /Users/jc/Programming/flamingo/firmware/uart-smoke BUILD=build-v2
```

The build produces these files under `build-v2/`.
The original revision-one image remains under `build/` for comparison.

| File | Contents |
| --- | --- |
| `uart-smoke-wrapped.bin` | Image for the SPI uploader at raw flash address `0x100` |
| `uart-smoke.bin` | CPU code body, with its reset vector at CPU address zero |
| `uart-smoke.ihx` | SDCC Intel HEX output |
| `uart-smoke.asm`, `uart-smoke.rst`, `uart-smoke.map` | Compiler assembly, relocated listing, and memory map |
| `manifest.json` | Image size, hashes, reset target, and hardware-test status |

The code stays in the first 32 KiB window, so it needs no code-bank switching.
SDCC supplies the reset vector and stack initialization.
The early startup hook disables interrupts and clears the page, bank, and processor-status registers.
The hook skips RAM initialization.
All variables receive explicit values before use.
The banner is a CODE-space constant.

## UART evidence

These addresses come from the exact ADT PDX image with SHA-256
`8b441038aeaeee522a2c1325e74902322f5fb2bb3294779635d55f24c2ab5982`.
They are XDATA registers, separate from the classic 8051 serial SFRs.

| Operation | PDX instructions | Use in this test |
| --- | --- | --- |
| UART setup | CPU `E4E1..E4FA` | `C004 \|= 02`, `C007 &= F7`, `CA2E \|= 01` |
| Transmit a byte | String writer at CPU `54E9` | Write to `C001` |
| Wait for an empty transmit FIFO | CPU `E6C9` | Wait for `(C006 & 1F) == 10` |

The [PDX instruction listing](../adt-re/images/as_usb4_240129_00_00_00_pdx/bank0/instructions.asm) preserves these bytes.
Revision one required the FIFO-empty value before it sent any byte.
Early board trials produced no UART banner, including through pySerial.

Revision two sends bytes directly, as the original string writer does.
It adds an uncalibrated software pause after each byte to limit the transmit rate.
The FIFO and other status values never prevent transmission.
The physical function of `CA2E` remains unresolved.
The test copies its exact PDX initialization operation.

No baud-divisor setup was identified in the PDX image.
Start the receiver at **921600 baud, 8N1**, with flow control disabled.
That rate comes from the [working PD project](https://github.com/tinygrad/asm2464pd-firmware/blob/aa25d2027e7efcf21ce579ccabc685db26575002/handmade/src/main.c).

The corrected UART connection received `U` and the revision-two banner at this rate.
The same capture reported `C006=10`, `C00E=00`, `C007=03`, and `CA2E=03`.
This result establishes SDCC boot and UART output for the revision-two image on this board.

Both the image revision and the wiring changed across the trials.
The trials do not isolate the effect of the direct transmitter writes.

## Program with the SPI adapter

Use the same SPI wiring and board power arrangement as the verified ADT write.
Hold bridge `RST_N` low while the SPI adapter owns the flash bus.
Connect the SPI programmer signals.
The programmer port below is the previously used `/dev/cu.usbmodem101`.
If that port changed, replace it with the current SPI programmer port.

Run a write session:

```sh
uv run /Users/jc/Programming/flamingo/firmware/program_flash.py \
  --port /dev/cu.usbmodem101 \
  --image /Users/jc/Programming/flamingo/firmware/uart-smoke/build-v2/uart-smoke-wrapped.bin \
  --address 0x100 \
  --out-dir /Users/jc/Programming/flamingo/firmware/programming/uart-smoke-write-4 \
  --unprotect --write
```

Use a new output directory for each attempt.
The uploader saves two matching backups of the affected sectors before it changes flash.
It preserves bytes outside the image, including configuration at `0x000..0x0FF`.
It compares the final sector contents and restores flash protection.
Old ADT bytes after the shorter test image remain stored, outside the new declared body length.
Revision two booted and produced the banner on this board after the UART wiring correction.

## Receive the banner

1. Disconnect board power and USB.
2. Disconnect the SPI programmer signals.
3. Remove the bridge reset jumper.
4. Connect board UART **TX** to the UART Pico **RX** input.
5. Connect their grounds.
6. Leave the UART Pico TX and power outputs disconnected.
7. Open the UART Pico serial port at 921600 baud, 8N1, without flow control.
8. Restore normal board power.

The existing UART Pico uses GP17 as its receive input.
Use the UART Pico USB serial port in the terminal, not the SPI programmer port.
Use pySerial to select 921600 baud on macOS:

```sh
uv run --no-project --with pyserial==3.5 python -m serial.tools.miniterm \
  /dev/cu.usbmodemYOUR_UART_PICO 921600 --raw
```

Replace the placeholder with the port used for the Pico loopback test.
Exit any existing `screen` session before you open this terminal.
Exit pySerial with **Ctrl-]**.
Its defaults are 8N1, no flow control, and no local echo.

Apple's bundled Screen has no 921600 entry in its baud table.
For that unsupported rate, Screen can leave the connection at 9600.
See [Apple's baud lookup](https://github.com/apple-oss-distributions/screen/blob/main/screen/tty.c#L1613-L1725).
pySerial uses the macOS custom-baud operation for this rate.
See the [pySerial macOS implementation](https://github.com/pyserial/pyserial/blob/v3.5/serial/serialposix.py#L193-L206).

The banner repeats so you can also attach the terminal after boot.
The pause is not a calibrated time interval.
PDX UART TX is also the MEMREPAIR power-on strap.
Its pull-up must remain effective during reset.
The connected Pico pin must remain an input.

## Scan receiver baud rates

The revision-two banner is readable at 921600 baud on this board.
This scan remains available for later UART faults.

Keep revision two installed and connect board TX to the Pico RX input, with common GND.
Leave the Pico TX wire disconnected.
Close `screen` or pySerial before the scan.
Run:

```sh
uv run /Users/jc/Programming/flamingo/firmware/scan_uart.py \
  --port /dev/cu.usbmodemYOUR_UART_PICO \
  --out-dir /Users/jc/Programming/flamingo/firmware/uart-captures/baud-scan-1
```

The scan listens at 14 requested rates, from 9600 through 3000000 baud.
It uses five seconds per rate, for approximately 73 seconds total.
It sends no UART data and keeps the Pico CDC connection active.
Each rate gets a raw binary capture and an entry in `summary.json`.
The output shows byte counts, hexadecimal bytes, escaped text, and any complete test banner.

The Pico applies baud changes during operation.
The requested rate is a software setting, not a measured wire rate.
Confirm a promising rate with repeated readable output in the terminal.
The uncalibrated firmware pause can exceed a capture window.
No captured bytes does not establish that the rate is wrong or the CPU failed to boot.

For a longer capture at one rate, add `--bauds 115200 --seconds 20` and use a new output directory.
Replace `115200` with the rate you want to inspect.

## Control with the original ADT boot path

The earlier baud scan captured no bytes before the UART wiring correction.
The corrected connection later received the revision-two banner at 921600 baud.
This optional control provides a separate comparison with the original ADT startup path.
This control retains the complete original ADT body, bank layout, and startup path.
It changes two reviewed instruction windows:

- UART initialization sends one `U` after its original three register operations.
- The reported version starts with `25` instead of `24`, as a USB-visible execution marker.

The version marker is diagnostic data, not a vendor firmware release.
The UART marker is transient, so open the receiver before board startup.
The builder requires the exact original image hash and checks the affected instructions.
It retains the original UART register effects and uses the existing transmit/return instructions at CPU `5388`.

Build the control image:

```sh
python3 /Users/jc/Programming/flamingo/firmware/uart-smoke/build_stock_control.py
```

Return to the SPI programming setup, with bridge reset held low.
Run:

```sh
uv run /Users/jc/Programming/flamingo/firmware/program_flash.py \
  --port /dev/cu.usbmodem101 \
  --image /Users/jc/Programming/flamingo/firmware/uart-smoke/build-stock-control/stock-uart-control.bin \
  --address 0x100 \
  --out-dir /Users/jc/Programming/flamingo/firmware/programming/stock-uart-control-write-1 \
  --unprotect --write
```

Disconnect board power and USB after programming.
Disconnect SPI signals and remove the bridge reset jumper.
Connect board UART TX to Pico GP17/RX, with common GND and Pico TX disconnected.
Open the UART receiver at 921600, 8N1, before restoring normal board power and USB.

The control is expected to enumerate over USB using the original firmware path.
Read only its reported version:

```sh
USB_DIAG_PYTHON="$(uv run /Users/jc/Programming/flamingo/firmware/diagnose_pdx_usb.py --print-python)"
sudo "$USB_DIAG_PYTHON" /Users/jc/Programming/flamingo/firmware/diagnose_pdx_usb.py \
  --detach-kernel-driver --version-only
```

Expected version: `250129_00_00_00`, with raw bytes `25 01 29 00 00 00`.
This marker confirms execution of the modified ADT image.
The revision-two banner separately establishes standalone SDCC boot and UART output.
The version-only command sends the existing fixed six-byte E4 read at XDATA `07F0`.

## Restore ADT firmware

Return to the SPI programming setup, with bridge reset held low.
Run:

```sh
uv run /Users/jc/Programming/flamingo/firmware/program_flash.py \
  --port /dev/cu.usbmodem101 \
  --image '/Users/jc/Programming/flamingo/outputs/pdx-firmware-research-2026-12-08/firmware/AS_USB4_240129_00_00_00  PDX.bin' \
  --address 0x100 \
  --out-dir /Users/jc/Programming/flamingo/firmware/programming/adt-pdx-restore-1 \
  --unprotect --write
```

Disconnect SPI signals and release reset before normal USB operation.
This restores the previously verified ADT image and preserves the existing configuration bytes.
