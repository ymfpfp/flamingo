# SPI flash access

`read_jedec_id.py` reads the flash ID through [zapta/spi_adapter](https://github.com/zapta/spi_adapter).
It sends only the read command `0x9F` and three dummy bytes in one SPI transaction.
It does not change the flash contents or registers.

For the working SDCC UART banner and the slot-power diagnostic, see
[Standalone UART and HDDPC tests](uart-smoke/README.md).
The power test uses UART logs and manual voltage measurements to check the slot-power path.
For the original ADT bridge image with startup HDDPC enabled, see
[ADT startup-power patch](adt-patches/README.md).

## Install the Pico adapter firmware

The hardware access scripts require the SPI-adapter firmware on the Pico.
The included [raspberry_pico.uf2](raspberry_pico.uf2) is for the original Raspberry Pi Pico with an RP2040.
This step replaces the Pico program.
It does not program the board's Winbond flash.

1. Disconnect power from the target board and Pico.
2. Disconnect all wires between the target board and Pico.
3. Hold the Pico BOOTSEL button while you connect the Pico to your computer through USB.
4. Release BOOTSEL after the `RPI-RP2` drive appears.
5. Copy `raspberry_pico.uf2` onto `RPI-RP2`.
6. Wait for the Pico to restart automatically.

The `RPI-RP2` drive disappears after the copy.
The adapter then appears as a serial port.
These steps follow the [Raspberry Pi UF2 instructions](https://www.raspberrypi.com/documentation/microcontrollers/c_sdk.html).

The UF2 comes from upstream commit [`81ce316`](https://github.com/zapta/spi_adapter/commit/81ce31637e9605e36f56d82275f935e335daf531).
That commit updates both the released firmware and the CS mapping to GP10 through GP13.
The [provenance file](raspberry_pico.uf2.provenance.json) records the source, checksums, and GPIO mapping.
The downloaded file matches the upstream Git blob and contains RP2040 UF2 blocks.
No physical device was flashed during these file checks.

## Connections

Use 3.3 V logic and a common GND.
Power the board normally.
Leave the adapter power outputs disconnected from the board.
Header pin 3 connects directly to the board supply.

| Adapter signal | Board SPI header | Flash leg |
| --- | --- | --- |
| GND | 2: GND | 4 |
| CS0 | 4: CS_N | 1 |
| CLK: GP18 | 5: CLK | 6 |
| MOSI: GP19 | 6: MOSI | 5 |
| MISO: GP16 | 7: MISO | 2 |

The [current adapter firmware](https://github.com/zapta/spi_adapter/blob/main/firmware/platformio/src/main.cpp) maps CS0 through CS3 to GP10 through GP13.
The upstream documentation lists older pins: GP20, GP21, GP22, and GP26.
Before you connect CS_N, make sure that the GPIO matches the firmware on your adapter.
The `--cs` argument selects a CS index, not a GPIO number.

The ASMedia bridge shares the SPI bus without an isolation switch.
Header pins 1 and 2 provide a jumper connection that holds the bridge in reset.
Whether reset releases the bridge SPI outputs remains unverified.
Before you run the script, make sure that the bridge releases the bus, or isolate its SPI outputs.
Reset alone does not establish bus isolation.
The script does not control reset or measure bus contention.
The adapter can keep its SPI outputs driven after the script exits.
Before normal boot, disconnect the adapter signal leads.

## Run

Run these commands from the repository root.
[uv](https://docs.astral.sh/uv/) installs the pinned Python dependency in an isolated environment.
The script requires Python 3.12 or newer because the upstream package uses that Python syntax.

List serial ports:

```sh
uv run firmware/read_jedec_id.py --list-ports
```

Replace the example port with your adapter port:

```sh
uv run firmware/read_jedec_id.py --port /dev/cu.usbmodem1101
```

On Windows, use a port such as `COM7`.
The defaults are mode 0, CS0, a 100 kHz clock, and three ID reads.
To select another CS index or a slower clock, use:

```sh
uv run firmware/read_jedec_id.py --port /dev/cu.usbmodem1101 --cs 1 --speed 25000
```

For an existing Python environment, install `spi-adapter==0.0.6`.
Then run the script with that environment's Python.

## Diagnose a failed read

After you meet the wiring and shared-bus requirements, add `--diagnose` to the ID command:

```sh
uv run firmware/read_jedec_id.py --port /dev/cu.usbmodem101 --diagnose
```

The option adds output to the same three ID reads.
It sends no additional SPI commands and does not change AUX inputs or reset.
The clock, CS index, and read count retain their defaults unless you specify other values.

The output includes the Python version, package version, and expected GPIO mapping for the included UF2.
The script does not detect the GPIO mapping of the connected adapter.
The `Adapter info` line describes the Pico adapter protocol.
A successful handshake establishes communication between the computer and Pico.
It does not establish communication with the flash.

Each read shows the requested transmit bytes and all returned receive bytes:

```text
  TX requested: 9F 00 00 00
  RX returned:  00 00 00 00
```

This example shows an all-zero response, not a recorded hardware result.
The first receive byte overlaps the opcode and has no defined value.
The script ignores that byte and uses the final three bytes as the ID.
The elapsed time measures the host round-trip, not the physical SPI clock.

| Result | Meaning |
| --- | --- |
| `EF 40 16` on every read | All reads match the expected device type. |
| `00 00 00` | The adapter sampled only LOW bits for the ID. The cause remains unknown. |
| `FF FF FF` | The adapter sampled only HIGH bits for the ID. The cause remains unknown. |
| A stable, different value | The response differs from the expected ID. Repetition alone does not establish valid flash communication. |
| Different values across reads | The ID is unstable, even if some reads match the expected ID. |
| No response or a byte count other than four | The adapter exchange failed. The script returns exit status 2. |

The summary counts each returned ID and all expected matches.
If a later exchange fails, the output retains the earlier results and identifies the failed stage.
Those earlier results do not establish a complete pass.
Software diagnostics cannot measure supply voltage, physical waveforms, or bridge bus release.

Run the regression tests without an adapter:

```sh
python3.13 -m unittest discover -s firmware -p 'test_*.py' -v
```

The tests use a simulated adapter and open no serial ports.

## Result

The expected ID is `EF 40 16`:

| Byte | Meaning |
| --- | --- |
| `EF` | Winbond manufacturer |
| `40` | Winbond memory type |
| `16` | Capacity code: 2^22 bytes, or 4 MiB / 32 Mbit |

This ID identifies the device type, not its unique serial number or firmware version.
See the identification table in the [Winbond datasheet](../datasheets/W25Q32JV.pdf).

For an ID read, exit status 0 means that all reads matched the expected ID.
Exit status 1 means that an ID was absent, unexpected, or unstable.
Exit status 2 means that the arguments, dependency, or adapter communication failed.
An ID of `FF FF FF` or `00 00 00` can result from wiring errors or bus contention.
Matching reads provide evidence that the basic SPI path works.
They do not establish reliable operation at the bridge boot clock or correct firmware contents.

## Back up before programming

By default, `backup_flash.py` reads the complete 4 MiB flash array twice.
It compares the files byte-for-byte and records their SHA-256 hashes.
It uses the same adapter, mode 0, CS0, and 100 kHz default clock as the ID reader.
The backup includes the main flash array and records the status registers.

Keep the bridge in reset and obey the shared-bus requirements in Connections.
Run this command from the repository root:

```sh
uv run firmware/backup_flash.py --port /dev/cu.usbmodem101 --out-dir firmware/backups/before-flash
```

The output directory must be new.
The script refuses an existing directory before it opens the adapter.
At 100 kHz, two reads require at least 11 minutes of SPI transfer time.
USB and host overhead add time.
Progress output identifies the current pass and byte count.

The script checks the JEDEC ID and status registers before and after each pass.
It stops for a wrong ID, a busy or suspended flash, an incomplete response, or a communication error.
It sends only read commands: `9F`, `05`, `35`, `15`, and `03`.
It does not erase, program, unlock, reset, or change the status registers.

| Output | Contents |
| --- | --- |
| `read-1.bin` | First complete read of the requested region. The default region is the full chip. |
| `read-2.bin` | Second complete read of the requested region. |
| `manifest.json` | Settings, ID and status observations, byte counts, hashes, scope, and comparison result. |
| A file with a `.partial` suffix | An incomplete pass. This file is not a verified backup. |

Exit status 0 requires two matching reads of the requested region and successful ID and status checks.
Exit status 1 means that the complete reads differ.
Exit status 2 means that an argument, adapter, flash-state, or file operation failed.
An interrupted run returns exit status 130 and retains its available files.
If a run fails, use a new output directory for the next run.
A repeated all-`FF` result is consistent with an erased array.

For a shorter inspection, add `--length` with a decimal or hexadecimal byte count.
This example reads the first 128 KiB twice:

```sh
uv run firmware/backup_flash.py --port /dev/cu.usbmodem101 --out-dir firmware/backups/inspect-128k --length 131072
```

At 100 kHz, these two reads require at least 21.3 seconds of SPI transfer time.
USB and host overhead add time.
The script starts each pass at address zero and stops at the requested byte count.
The remaining flash stays unread.
`--length 0x20000` selects the same 128 KiB region.
The byte count must be positive and cannot exceed 4,194,304.

For a successful partial inspection, the manifest records `state: partial-verified`, `scope: partial-region`, and `requested_region_verified: true`.
Its `verified` field stays `false` because the result is not a full backup.
A successful full backup records `scope: full-chip` and sets both verification fields to `true`.
Use the full backup command before programming.

## Flash uploader

`program_flash.py` places the exact file bytes at an explicit raw flash address.
The default is a read-only preview.
The tool does not infer the firmware format or its destination from the filename.

Set `FLAMINGO_FLASH_IMAGE` to the confirmed image path.
Set `FLAMINGO_FLASH_ADDRESS` to its confirmed raw byte address.
Run the preview from the repository root:

```sh
uv run firmware/program_flash.py \
  --port /dev/cu.usbmodem101 \
  --image "$FLAMINGO_FLASH_IMAGE" \
  --address "$FLAMINGO_FLASH_ADDRESS" \
  --out-dir firmware/programming/preview
```

The script reads only the 4 KiB sectors that the file touches.
It reads those sectors twice and requires matching data and stable ID and status checks.
It saves both original dumps, the image, and the intended sector contents before any flash change.
Bytes outside the image retain their saved values, including the first and last sectors of an unaligned image.

After you review the image, address, and preview, run a write session in a new directory:

```sh
uv run firmware/program_flash.py \
  --port /dev/cu.usbmodem101 \
  --image "$FLAMINGO_FLASH_IMAGE" \
  --address "$FLAMINGO_FLASH_ADDRESS" \
  --out-dir firmware/programming/write-1 \
  --write --unprotect
```

`--write` enables erase and program commands.
If block protection is set, `--unprotect` permits a temporary volatile change to the SR1 block-protect bits.
The recorded board backup has SR1=`1C`, SR2=`02`, and SR3=`60`, with whole-array protection selected.
For that state, the temporary SR1 value is `00`.
The tool preserves SR2, including Quad Enable, and SR3.
It restores the saved pre-operation status settings before it reports success.

The temporary status change uses `50` followed by `01` with exactly one SR1 data byte.
The script establishes WEL=`0` first and reads back all three status registers afterward.
It does not write the nonvolatile status settings or clear individual locks, CMP, SRP, or SRL.
When a protection change is necessary, unsupported protection modes or locked status settings cause refusal.

For each changed sector, the uploader enables writing, erases 4 KiB, and checks for erased bytes.
It programs chunks of at most 252 bytes without crossing a 256-byte flash page boundary.
Each erase and program command has a completion check with a bounded timeout.
The script checks every changed sector and then compares the complete affected span with the intended bytes.
This final comparison includes the saved bytes outside the supplied image.
Unchanged sectors receive no erase or program command.

| Session file | Contents |
| --- | --- |
| `image.bin` | Exact source file bytes and their hash in the manifest. |
| `before-1.bin`, `before-2.bin` | Matching backups of the entire affected sector span. |
| `desired.bin` | Source bytes overlaid on the saved sector contents. |
| `readback.bin` | Final readback of the entire affected span, when that read completes. |
| `failed-sector-XXXXXX.bin` | A sector readback that differs from the intended bytes. |
| `manifest.json` | Address, range, hashes, progress, status observations, and verification or error results. |

Exit status 0 means that the preview completed or the write and final checks passed.
The manifest distinguishes `preview` from `verified`.
Exit status 1 means that a byte comparison failed.
Exit status 2 means that an input, adapter, flash-state, file operation, or cleanup check failed.
An interrupted run returns exit status 130.
If communication remains available and the flash becomes idle, the tool attempts protection restoration after an error or interruption.
An interrupted write can leave a sector incomplete. The saved sector dumps remain available for recovery.
If cleanup fails, the output reports protection restoration as unverified.

The uploader verifies stored bytes. It does not establish that the board boots or that a firmware image suits Flamingo.
Static analysis of the explicitly PDX-labelled vendor firmware now supports a primary payload base of `0x100`.
Boot validation and the required configuration contents remain unresolved.
The existing full backup is all `FF`, so it supplies no populated configuration.

## Firmware programming sequence

1. Save a verified backup with the command in Back up before programming.
2. Select an image for the ASM2464PDX and record its source and hash.
3. Establish the image format, destination addresses, and configuration regions for this board.
4. Run the uploader preview for the confirmed image and address.
5. Run a write session and require successful readback and status checks.
6. Disconnect power from the target and Pico.
7. Disconnect the Pico signal leads and remove the bridge reset jumper.
8. Restore target power and examine USB attachment and PCIe enumeration.

The repository contains a generic raw SPI uploader, but no selected ASM2464PDX image and destination layout.
A code-only binary and a complete flash image can require different layouts.
For example, the [tinygrad ASM2464PD flash tool](https://github.com/tinygrad/asm2464pd-firmware/blob/master/flash.py) writes configuration separately from code.
That project targets ASM2464PD. Its layout does not establish compatibility with this ASM2464PDX board.

### ADT firmware candidate

The [ADT-Link UT3G page](https://www.adt.link/product/UT3G.html) links its official firmware and MPTool archive.
The [package provenance](adt-ut3g-package.provenance.json) records the download URL, archive hash, and hashes of all 18 included firmware binaries.
The archive contains `AS_USB4_240129_00_00_00  PDX.bin`, which the vendor filename explicitly labels PDX.
It also contains the newer-named `AS_USB4_260410_00_00_00.bin`.
The filename suffix alone does not establish compatibility with Flamingo.

Every binary contains 98,016 bytes: a length prefix, a code body, an `A5` marker, an additive checksum, and CRC32.
All 18 files pass those format checks.
These files are update payloads, not complete 4 MiB flash dumps.
The updater address calculations in the explicitly PDX-labelled image are documented in PDX updater address evidence.
The required configuration contents and boot behavior on this board remain unverified.
The latest packaged tool defaults to `AS_USB4_250123_85_00_00.bin`, a different family from the explicitly PDX-labelled image.

### PDX updater address evidence

The [static evidence](../outputs/pdx-firmware-research-2026-12-08/analysis/pdx-updater-address-evidence.json) records exact instruction bytes and offsets.
The [instruction listing](../outputs/pdx-firmware-research-2026-12-08/analysis/pdx-updater-address-instructions.txt) shows the decoded code windows.
The source is `AS_USB4_240129_00_00_00  PDX.bin`, SHA-256 `8b441038aeaeee522a2c1325e74902322f5fb2bb3294779635d55f24c2ab5982`.
All recorded bytes and file offsets match that source.

| Region | Address inferred from PDX updater code |
| --- | --- |
| First primary configuration table | `0x000000`, 128 bytes |
| Second primary configuration table | `0x000080`, 128 bytes |
| First primary firmware segment | `0x000100` plus segment offset |
| Second primary firmware segment | `0x010000` plus segment offset |
| Alternate region | The same addresses plus `0x020000` |

The second firmware segment continues the first: `0x100 + 0xFF00 = 0x10000`.
These calculations reach the SPI page-program driver and its physical address registers.
This is PDX-specific updater evidence. It is not a capture or disassembly of the internal boot ROM.
It does not establish the configuration contents, boot selection, or image validation requirements for an erased chip.
A passive capture of the PDX boot SPI traffic can test which addresses the ROM reads.
An initial read can continue through several regions, so its starting address alone does not identify the firmware base.

## USB bring-up diagnostics on macOS

`diagnose_pdx_usb.py` reads the running controller through its USB mass-storage interface.
It selects only USB VID:PID `174c:2461` and requires a unique target.
It sends fixed SCSI inquiry, register-read, and configuration-read commands.
It sends no flash-programming or register-write commands.
The PDX vendor-read handler can change runtime timer controls.

The [USB command evidence](../outputs/pdx-firmware-research-2026-12-08/analysis/pdx-usb-read-evidence.json) records the exact PDX instructions and vendor-tool command fields.

| Diagnostic | Target | Interpretation |
| --- | --- | --- |
| Firmware version | XDATA `0x07F0`, six bytes | The selected PDX image initializes this value to `24 01 29 00 00 00`. |
| HDDPC control | XDATA `0xC656`, bit 5 | The public PD register map identifies this bit as HDDPC control. Physical PDX output remains unmeasured. |
| Runtime state | XDATA `0x0A89`, `0x0A2A`, `0x0B27` through `0x0B2D` | These values support comparison with the recovered state checks. Their full meanings remain unresolved. |
| Readiness gates | XDATA `0x0B62`, `0xB480`, `0x0B3B`, `0x0B8C` | These checks can prevent the readiness request from reaching the HDDPC enable call. |
| Connection state | Selected port, four port-phase entries, and later readiness conditions | These values distinguish additional return paths that can report no medium. |
| Primary configuration | Two 128-byte tables | Table 0 uses marker `5A` at byte 126 and an additive checksum at byte 127. Table 1 remains raw. |

Before USB operation, disconnect the SPI programmer signals.
Remove the bridge reset jumper.
Power Flamingo normally.
Connect its USB cable to the Mac.
Run these commands from the repository root.

List the matching USB devices:

```sh
uv run firmware/diagnose_pdx_usb.py --list
```

The list operation reads USB descriptors without claiming the storage interface.

If macOS owns the storage interface, use explicit capture:

```sh
USB_DIAG_PYTHON="$(uv run firmware/diagnose_pdx_usb.py --print-python)"
sudo "$USB_DIAG_PYTHON" firmware/diagnose_pdx_usb.py --detach-kernel-driver --probe-media
```

The first command prepares the Python environment without USB access.
The second command uses that environment with the privileges required for USB capture.
Capture can briefly disconnect and re-enumerate the device.
If the target exposes disk media, the tool refuses capture.
If the Mac registry does not identify a unique target, the tool refuses capture.

`--probe-media` sends one normal SCSI readiness request.
The firmware can enable SSD power in response to this request.
If the device reports ready, the tool reads its capacity.
The tool then reads the HDDPC control again.
Omit `--probe-media` to omit the readiness and capacity requests.
Sense `02/3A/00` means that the bridge reports no medium.
This response does not establish that the SSD is physically absent or faulty.
The [readiness evidence](../outputs/pdx-firmware-research-2026-12-08/analysis/pdx-readiness-gates.json) records the early return paths and the additional sense path.

If a USB transfer or response frame fails, the tool stops the session.
The normal output shows diagnostic results and compact state values.
Add `--verbose` to show command bytes, response bytes, USB status, and transfer lengths.
No live-device result is implied by the hardware-free protocol tests.

Use `--version-only` to read only the six runtime version bytes.
It prints the reported version and raw bytes without an expected-version comparison.
This mode omits presence, configuration, readiness, and capacity reads.

The firmware version reports runtime initialization, not a complete firmware hash.
A set HDDPC control bit does not establish the pin voltage or slot voltage.
A valid configuration checksum does not establish compatibility with Flamingo.

### Card-presence input comparison

Flamingo connects `ASM_PRESENT_N` to PDX GPIO2 through the zero-ohm presence link.
In the single-x4 layout, the PDX datasheet assigns card presence to GPIO2.
The [PD register map](https://github.com/tinygrad/asm2464pd-firmware/blob/aa25d2027e7efcf21ce579ccabc685db26575002/handmade/src/registers.h#L2520-L2526) places GPIO2 input at `C650`, bit 2.
This input mapping remains unconfirmed on PDX.
The PDX firmware itself reads `C650`, but that code tests bit 3.

`--presence-only` reads the expected firmware version and the candidate input byte.
It omits the configuration reads, readiness request, and capacity request.

1. Disconnect ATX and all USB power.
2. Remove the PCIe card.
3. Restore normal board power and the USB connection to the Mac.
4. Run the focused input read:

```sh
USB_DIAG_PYTHON="$(uv run firmware/diagnose_pdx_usb.py --print-python)"
sudo "$USB_DIAG_PYTHON" firmware/diagnose_pdx_usb.py --detach-kernel-driver --presence-only
```

5. Record the raw byte and candidate bit level.
6. Disconnect ATX and all USB power.
7. Insert the PCIe card.
8. Restore normal board power and the USB connection to the Mac.
9. Run the same focused input read.
10. Compare the raw bytes and candidate bit levels.

HIGH with the card removed and LOW with it inserted supports the proposed input mapping and onward presence connection.
If the bit does not change, the result remains inconclusive.
An open link and an incorrect PDX input mapping can both cause that result.
The [presence evidence](../outputs/pdx-firmware-research-2026-12-08/analysis/pdx-presence-input-evidence.json) separates the wiring facts from the mapping inference.

## Adapter SPI loopback

This test checks the Pico SPI transmit and receive paths without the target board.
The AUX probe test checks a different GPIO input path.

1. Disconnect power from both boards.
2. Disconnect every wire between the Pico and target board.
3. Connect Pico GP19 (MOSI) directly to Pico GP16 (MISO) with one jumper.
4. Connect the Pico to your computer through USB.

Run:

```sh
uv run firmware/read_jedec_id.py --port /dev/cu.usbmodem101 --loopback
```

The script sends one pattern and compares every received byte with that pattern.
The expected output includes:

```text
Sent:     9F A5 5A 00 FF
Received: 9F A5 5A 00 FF
PASS: Adapter SPI transmit/receive loopback matched all five bytes.
```

Exit status 0 means that the loopback matched.
Exit status 1 means that the received bytes differed.
A match does not establish the CS or CLK waveform at the target board.
Before you reconnect the target board, disconnect Pico USB.
Then remove the GP19-to-GP16 jumper.

## Bus release without external resistors

`probe_spi_release.py` uses the adapter AUX inputs and their internal weak pull-ups and pull-downs.
It does not configure an output or send SPI commands.
It uses the same Python dependency as the ID script.

Before you connect or move a probe, disconnect power from both boards.
For powered voltage measurements, set the meter to DC volts.
Connect the black meter lead to COM and the red lead to the V/ohm terminal.
Use the labeled header signal and GND points for powered measurements.
Secure the probes with power off before you apply power.
Before you reposition a probe, disconnect power from both boards.
Resistance and continuity measurements require both boards to be unpowered.
Disconnect all adapter SPI signal leads from the board.
Leave the adapter power outputs disconnected from the board.
Connect a common GND between the boards.
Jumper board header RST_N to GND before you power the board.
Connect adapter GP0 (AUX0) to the signal under examination.
The GPIO mapping applies to the RP2040 adapters in the upstream documentation.

For CLK, MOSI, or MISO, first make sure that CS_N measures near 3.3 V.
Run the helper for the connected signal:

```sh
uv run firmware/probe_spi_release.py --port /dev/cu.usbmodem1101 --signal CLK
```

For each signal, use the matching `--signal` argument.
The helper holds each pull for five seconds and samples the digital input.
Its digital result does not require a meter probe on the tested CLK, MOSI, or MISO line.
For a longer meter interval, add `--seconds 15`.
A released, otherwise unloaded signal measures near 3.3 V with the pull-up and near 0 V with the pull-down.
Internal bias resistors can affect these readings.
Following both pulls provides evidence of release in the measured reset state.
It does not rule out brief activity during startup or reset transitions.
A constant voltage without a pull test does not establish release.

For CS_N, the board already has a 10 kOhm pull-up.
The adapter weak pull-down can leave CS_N at a digital HIGH even with a released bridge output.
For this test, connect GP0 to CS_N and a second AUX input, GP1, to CLK.
The helper uses the second weak pull-down to hold CLK low while the CS voltage changes.
It stops if CLK does not remain digitally LOW.

```sh
uv run firmware/probe_spi_release.py --port /dev/cu.usbmodem1101 --signal CS_N
```

Measure CS_N to board GND during both pull intervals.
A voltage decrease with the pull-down is consistent with a released CS line.
Little or no decrease needs further investigation.
The helper reports this CS test as inconclusive because the internal pull resistance is not calibrated.
It does not report an automatic pass for CS_N.

Exit status 0 means that CLK, MOSI, or MISO followed both weak pulls.
Exit status 1 means that the signal did not follow both weak pulls.
Exit status 2 means that the setup or adapter communication failed.
Exit status 3 means that CS_N requires manual interpretation of the meter readings.

The adapter API has no input mode without pulls.
The helper normally leaves the AUX inputs with weak pull-ups.
If CS_N cannot return HIGH, it leaves the second AUX input with a pull-down on CLK.
Before normal boot or SPI access, disconnect the AUX probe leads.
Keep the bridge reset jumper installed for external SPI access.
