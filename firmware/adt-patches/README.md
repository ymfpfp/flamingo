# ADT PDX power and initialization patches

The default startup-power profile requests HDDPC ON during GPIO initialization.
It keeps the original USB and PCIe code, bank layout, and initialization paths.
It does not replace the firmware with the standalone UART probe.
UART reception is not required, and this patch adds no UART banner.

The patch changes the initial output latch before the original output-control and mode operations.
This order differs from the successful standalone probe, which initialized OFF before it requested ON.
Normal shutdown and recovery can still turn the output OFF.
If HDDPC is already ON, the `E02E` enable routine skips its software-flag write.
Later state-machine behavior therefore still needs a board test.
The patch does not clear readiness flags or report a PCIe connection as ready.
Slot power alone does not establish USB4, PCIe, NVMe, or disk operation.

## Current USB4 cable limitation

The user identified the direct Mac-to-Flamingo cable as the cable supplied with an iPhone.
Apple documents USB2 data support for that included charge cable.
The cable cannot carry a USB4 connection.
This explains the captured USB2 selection without requiring a missing USB4 capability bit.

The valid version-28 trace contains Identity UFP VDO `6D80000B`, with USB4 capability set.
The Mac cached the same four Identity VDOs on `Port-USB-C@2`.
The captured Enter_USB request selects USB2 and encodes cable speed zero.
The local `NotSupported` response follows that request and does not explain its initial mode selection.

Use a certified USB4 40 Gb/s or Thunderbolt 4 cable for the next connection test.
Keep the existing firmware during that cable comparison.
Then capture `system_profiler SPThunderboltDataType` and the UART trace after a cold boot.
The replacement cable removes a known limitation.
The remaining USB4 path still needs a board test.

Sources: [Apple's included iPhone cable documentation](https://support.apple.com/en-au/105099),
[Apple's 60W charge cable specification](https://www.apple.com/shop/product/mw493am/a/60w-usb-c-charge-cable-1-m).

## Inspect USB4 discovery before another flash

The board still used USB2 after the PCIe card was removed.
This result weakens a direct card-presence explanation.
It does not exclude indirect effects through power or firmware policy.
The next capture reads the current firmware policy and PD message fields.
This diagnostic update needs no firmware reflash.

Run:

```sh
USB_DIAG_PYTHON="$(uv run /Users/jc/Programming/flamingo/firmware/diagnose_pdx_usb.py --print-python)"
sudo "$USB_DIAG_PYTHON" /Users/jc/Programming/flamingo/firmware/diagnose_pdx_usb.py \
  --detach-kernel-driver --usb4-entry-only \
  2>&1 | tee /private/tmp/flamingo-usb4-entry-1.log
```

This mode accepts the original version-`24` marker or local version-`26` and version-`27` markers before it reads further state.
A complete capture uses five fixed E4 reads for 11 data bytes:

| XDATA address | Bytes | Purpose |
| --- | --- | --- |
| `07F0` | 6 | Runtime version |
| `0A29` | 2 | Raw fields `0A29` and `0A2A` |
| `0AE8` | 1 | Current recovery-policy state |
| `0AF6` | 1 | Parsed PD header revision code |
| `0AD6` | 1 | Shared parser scratch byte |

The Enter_USB parser temporarily uses `0AD6` for its mode selector.
In that parser, the values are `0` for USB2, `1` for USB3.2, and `2` for USB4.
Other code also writes this byte, including the VDM parser.
This capture cannot establish which writer supplied the observed value.
Do not interpret `0AD6` as a stored history of the last negotiated mode.
These fields do not measure the active link speed or record a packet trace.
The revision code alone does not establish the capabilities of the cable or the card.

In the reviewed code, nonzero `0AE8` diverts the normal Discover Identity handler.
This state can reflect a persistent recovery marker at raw flash address `0x18000`.
It is not an established cable-type flag.
Do not clear the state or erase the marker without a separate, reviewed procedure.

With `0AE8=00`, `0AF6=02`, and nonzero low two bits of `0A29`, the reviewed constructor sets the USB4 capability bit.
This result describes the local Identity response builder.
It does not prove that the Mac received or accepted that response.
Other PD revision paths need separate review before their capability fields can be interpreted.

This capture sends no configuration-table read, SCSI readiness request, flash-programming command, or register-write command.
The original E4 handler can change runtime timer controls.
The reads are sequential, so the values can change between commands.

### Inspect retained PD messages when UART is unreadable

The board stayed at USB2 in both USB-C plug orientations.
The sampled policy permits a USB4-capable Identity reply.
Garbled UART text cannot reliably distinguish the mode strings.

Read the current PD buffers with this command:

```sh
USB_DIAG_PYTHON="$(uv run /Users/jc/Programming/flamingo/firmware/diagnose_pdx_usb.py --print-python)"
sudo "$USB_DIAG_PYTHON" /Users/jc/Programming/flamingo/firmware/diagnose_pdx_usb.py \
  --detach-kernel-driver --pd-buffers-only \
  2>&1 | tee /private/tmp/flamingo-pd-buffers-1.log
```

This diagnostic needs no firmware reflash.
It checks the version and receive-buffer layout before it reads the active slots.
It reads each slot's header and first data object, plus the current Identity transmit buffer.
It checks the receive-buffer metadata again before it decodes candidate messages.

An Enter_USB candidate reports the requested mode encoded in a retained data object.
An Identity candidate reports the USB4 capability bit in the current transmit buffer.
Neither result establishes transmission, acceptance, or physical link speed.
These mutable buffers can contain stale or torn data, even when metadata is unchanged.
An earlier request or reply can be overwritten before this read.
The diagnostic does not capture CRC, SOP channel, timestamps, or message order.

The fixed read inventory and instruction evidence are in
[`pd_buffer_evidence.json`](../adt-re/src/pd_buffer_evidence.json).

## Capture the Identity reply with trace version 28

This image keeps the version-27 startup experiment and adds two UART hooks.
The first hook records an Identity message after the local transmitter completion point.
The second hook records an Enter_USB request after its handler returns.
The second record also includes the current local response header.

These hooks run after the original response routine.
They do not reserve persistent capture RAM or change the advertised capability fields.
They temporarily mask CPU interrupts while UART characters drain.
The added interrupt latency can change negotiation behavior.
This image is an observation experiment, not a USB4 fix.

The image uses reviewed zero padding at bank-zero CPU addresses `E900..EC1F`.
Its original body length and bank-one boundary stay unchanged.
Static analysis found no code or constant-pointer reference to that padding.
Physical memory aliases and computed references remain unresolved.

### Build and write

The prepared image is `build-pd-trace/adt-pdx-pd-trace.bin`.
Its runtime version marker is `280129_00_00_00`.
The image SHA-256 is `6b58c413f6749cd07465dcb755afa8d82bc1b923a900e84e0bedce8ae17a4cc2`.
SDCC's assembler and linker can rebuild it offline:

```sh
python3.13 /Users/jc/Programming/flamingo/firmware/adt-patches/build_pd_trace_patch.py
```

1. Disconnect the board USB cable.
2. Connect the SPI programmer with the established wiring and common GND.
3. Keep the Pico power outputs disconnected.
4. Hold board `RST_N` at GND.
5. Use board power for the flash operation.
6. Write the image with this command:

```sh
uv run /Users/jc/Programming/flamingo/firmware/program_flash.py \
  --port /dev/cu.usbmodem101 \
  --image /Users/jc/Programming/flamingo/firmware/adt-patches/build-pd-trace/adt-pdx-pd-trace.bin \
  --address 0x100 \
  --out-dir /Users/jc/Programming/flamingo/firmware/programming/adt-pd-trace-write-1 \
  --unprotect --write
```

Use the actual SPI Pico port and a new output directory.
The uploader shows progress and saves the affected-sector backups and readback.

### Capture one cold boot

1. Remove board power after the write completes.
2. Disconnect the SPI programmer signal wires and its USB cable.
3. Remove the `RST_N` jumper.
4. Connect board UART TX to the UART Pico GP17/RX, with common GND.
5. Keep Pico TX and power outputs disconnected.
6. Close other serial readers.
7. Start the capture command with the actual UART Pico port:

```sh
uv run /Users/jc/Programming/flamingo/firmware/capture_pdx_pd_trace.py \
  --port /dev/cu.usbmodem101 \
  --seconds 60 \
  --out-dir /Users/jc/Programming/flamingo/firmware/uart-captures/pd-trace-1
```

8. After `UART open. Cold-boot Flamingo now.`, restore board power.
9. Connect the board USB cable to the Mac.

The SPI Pico and UART Pico can receive the same port name at different times.
The capture uses the UART Pico port at 921600 baud, 8N1.
It sends no UART data and makes no USB diagnostic requests.

The terminal shows complete records with valid CRC-8 checksums.
`uart.raw` preserves every received byte, including stock messages and damaged records.
`summary.json` preserves the decoded records and error counts.
The UART checksum is separate from the USB PD packet CRC.

### Interpret the records

An `I` record contains the original request prefix and the current Identity transmit buffer.
A valid ACK layout exposes the USB4 capability, modal-operation flag, and Thunderbolt alternate-mode flag.
A wrong length or incompatible layout prevents capability inference.
An `E` record exposes the handled Enter_USB request and current Accept, Reject, or other local response.

The transmitter completion flag does not establish GoodCRC, host receipt, or host acceptance.
Only an external PD analyzer can directly show the packets on the CC wire.
Hardware continues to receive messages during the UART trace, so sequential reads can still contain changing bytes.
The trace has no persistent history or sequence counter.
An absent record can reflect an unvisited hook, UART loss, a timeout, or a stack/page guard.

The hooks preserve CPU registers, page selection, interrupt settings, and original control-flow exits.
They require three free stack bytes before the stack guard can run.
The guard rejects a high stack before it adds the remaining saved state.
UART polling has an instruction bound but no measured time limit.

For an uninstrumented comparison, use the SPI procedure to restore version 27:

```sh
uv run /Users/jc/Programming/flamingo/firmware/program_flash.py \
  --port /dev/cu.usbmodem101 \
  --image /Users/jc/Programming/flamingo/firmware/adt-patches/build-hddpc-init/adt-pdx-hddpc-init.bin \
  --address 0x100 \
  --out-dir /Users/jc/Programming/flamingo/firmware/programming/adt-pd-trace-restore-27-1 \
  --unprotect --write
```

The source guards, hook bytes, and placement evidence are in `pd_trace_evidence.json`.

## Controlled initialization experiment

The `--initialize` profile keeps the startup power patch and requests the original initialization schedule.
The earlier startup-power image kept the adapter LED ON, but no physical NVMe disk appeared.
Its focused snapshot included these values:

| Field | Reported value |
| --- | --- |
| Version, `C656` | `260129_00_00_00`, `20` |
| `E795`, `0A29`, `0A2A`, `0A89` | `39`, `85`, `04`, `02` |
| `0B27..0B2D` | `01 01 01 01 01 01 01` |
| `0A8A`, `0B8A` | `55`, `55` |
| `0B8B..0B8D`, `CC1D`, `CC5D`, `0B3D` | All `00` |
| `B432`, `E765`, `0B62`, `0872` | `07`, `00`, `01`, `10` |
| `09A3`, `05B5`, `09A7` | All `00` |

Treat the `55` values as raw bytes. They do not establish 85 recovery calls or a stopped CPU.
The original code selects runtime mode `85` from `E795` bits 1 and 5 for this reported value.
Thus, this experiment overrides an intentional initialization policy under that mode.
It does not establish that the skipped path caused the missing disk.

The new profile changes four body bytes relative to the original image:

| Body offset | Original bytes | Patched bytes | Effect |
| --- | --- | --- | --- |
| `0x51A3` | `54 DF` | `44 20` | Keep the startup HDDPC ON request |
| `0x2048` | `08` | `00` | Make the `JNZ` target the next instruction, at CPU `2049` |
| `0x4CB4` | `24` | `27` | Use the local version marker `270129_00_00_00` |

The complete branch changes from `70 08` to `70 00`.
It bypasses only the `0B2D` override in the initial phase decision.
The request gate, initial phase check, and `0A2A == 4` condition remain active.
The original `0B62`, `B432`, and `E765` readiness tests also remain active.
The patch changes no readiness value and does not report a link as ready.

The selected phase uses the original `CC5D` timer path.
Recovery can then call `A8E2`, `CD24(1)`, and `E805(1)` through the existing phase-`10` path.
That path includes controller operations beyond the HDDPC latch.
It can also enable the original second output through `C657` and `C65C` bit 2.
The physical role of that output remains unresolved.
Normal recovery can switch the outputs OFF and ON.
This is an initialization experiment, not a promised NVMe fix.

The [patch evidence](initialization_patch_evidence.json) records the exact instructions, call chain, prior snapshot, and limits.

### Build and program the initialization profile

Run:

```sh
python3 /Users/jc/Programming/flamingo/firmware/adt-patches/build_hddpc_patch.py --initialize
```

The output is `build-hddpc-init/adt-pdx-hddpc-init.bin`, with SHA-256:

```text
d6442f1893b9d38b73ca76161b585731e6d27277fb48ae0104c0fcf496d4b360
```

Hold bridge `RST_N` low while the SPI programmer owns the flash bus.
Run:

```sh
uv run /Users/jc/Programming/flamingo/firmware/program_flash.py \
  --port /dev/cu.usbmodem101 \
  --image /Users/jc/Programming/flamingo/firmware/adt-patches/build-hddpc-init/adt-pdx-hddpc-init.bin \
  --address 0x100 \
  --out-dir /Users/jc/Programming/flamingo/firmware/programming/adt-hddpc-init-write-1 \
  --unprotect --write
```

Use a fresh output directory for every attempt.
The uploader preserves the configuration bytes before raw address `0x100`.

### Cold boot and capture once

1. Disconnect normal ATX power and USB.
2. Disconnect the SPI programmer signals.
3. Remove the bridge reset jumper.
4. Install the card while the board remains unpowered.
5. Keep the USB cable disconnected.
6. Restore normal ATX power.
7. Wait about five seconds.
8. Connect the normal USB cable to the Mac.

Five seconds is a practical test interval. It is not a measured firmware-completion deadline.
UART reception is not required.
Run the focused capture once after this cold boot:

```sh
USB_DIAG_PYTHON="$(uv run /Users/jc/Programming/flamingo/firmware/diagnose_pdx_usb.py --print-python)"
sudo "$USB_DIAG_PYTHON" /Users/jc/Programming/flamingo/firmware/diagnose_pdx_usb.py \
  --detach-kernel-driver --initialization-only --verbose \
  2>&1 | tee /private/tmp/flamingo-adt-hddpc-init-1.log
```

The diagnostic recognizes `270129_00_00_00`, with raw version bytes `27 01 29 00 00 00`.
The log records sequential reads, not an atomic boot trace.
The vendor-read handler can change runtime timer controls, so repeated captures are not independent observations of unchanged state.

Useful progress includes an initialized `0B8A` value with changed timer state, or additional evidence that the original handshake ran.
The saved `09A7` value and raw `E765` bits provide comparisons with the earlier snapshot.
An unchanged `09A7=00` alone does not prove that the handshake ran.
Cleanup can write `0872=10` again after the initialization path clears it.
Thus, phase `10` alone does not establish that initialization failed to run.
If the snapshots remain ambiguous, a later UART marker can identify the executed calls.
This profile adds no such marker and makes no NVMe success claim.

Use the read-only macOS commands under [Confirm the result](#confirm-the-result) to inspect any external disk.
If a disk appears, confirm its identity and capacity before you declare a successful result.

### Return to the startup-power profile

The previous version-`26` image remains available at `build-hddpc-startup/adt-pdx-hddpc-startup.bin`.
Its SHA-256 is:

```text
a8642e573f68f6ff3ae03d30c8b729d6c03fbc520b43c16546fada0d746ae28b
```

Use the same reset-low SPI procedure to write that image at `0x100`.
Run:

```sh
uv run /Users/jc/Programming/flamingo/firmware/program_flash.py \
  --port /dev/cu.usbmodem101 \
  --image /Users/jc/Programming/flamingo/firmware/adt-patches/build-hddpc-startup/adt-pdx-hddpc-startup.bin \
  --address 0x100 \
  --out-dir /Users/jc/Programming/flamingo/firmware/programming/adt-hddpc-startup-restore-1 \
  --unprotect --write
```

If that restore directory already exists, use a fresh output directory.
The default build command below recreates this version-`26` image.
The [original-image restore](#restore-the-original-adt-image) remains available for the unmodified vendor image.

## Build the startup-power profile

Run:

```sh
python3 /Users/jc/Programming/flamingo/firmware/adt-patches/build_hddpc_patch.py
```

The output image is:

```text
/Users/jc/Programming/flamingo/firmware/adt-patches/build-hddpc-startup/adt-pdx-hddpc-startup.bin
```

The builder requires the exact original `AS_USB4_240129_00_00_00  PDX.bin`.
Its SHA-256 must equal:

```text
8b441038aeaeee522a2c1325e74902322f5fb2bb3294779635d55f24c2ab5982
```

The builder confirms the source hash, wrapper integrity, and original instruction bytes before it changes the image.
Only three body bytes change:

| Body offset | Original bytes | Patched bytes | Effect |
| --- | --- | --- | --- |
| `0x51A3` | `54 DF` | `44 20` | Replace `C656 &= DF` with `C656 \|= 20` during startup |
| `0x4CB4` | `24` | `26` | Add a distinct runtime version marker |

The body remains 98,006 bytes, with no code relocation.
The wrapper remains 98,016 bytes: a four-byte body length, the body, `A5`, an additive checksum, and CRC32.
The length and CRC32 use little-endian byte order.
The builder updates the checksum and CRC32.
The original USB and PCIe instructions remain unchanged.
The uploader preserves configuration at raw flash addresses `0x000..0x0FF`.

The new marker is `260129_00_00_00`, with raw bytes `26 01 29 00 00 00`.
This value identifies the local patch. It is not a vendor firmware release.

## Program and cold boot

Use the SPI wiring and board power arrangement from the previous image writes.
Hold bridge `RST_N` low while the SPI programmer owns the flash bus.
Run:

```sh
uv run /Users/jc/Programming/flamingo/firmware/program_flash.py \
  --port /dev/cu.usbmodem101 \
  --image /Users/jc/Programming/flamingo/firmware/adt-patches/build-hddpc-startup/adt-pdx-hddpc-startup.bin \
  --address 0x100 \
  --out-dir /Users/jc/Programming/flamingo/firmware/programming/adt-hddpc-startup-write-1 \
  --unprotect --write
```

Use a new output directory for every write attempt.
If the example directory exists, change its suffix before the next attempt.
The uploader saves two matching backups and compares the final flash contents.
Its successful comparison establishes the stored bytes, not successful firmware operation.

After the write, cold boot the board:

1. Disconnect board power and USB.
2. Disconnect the SPI programmer signals.
3. Remove the bridge reset jumper.
4. Install the card for the normal board test.
5. Restore normal board power.
6. Connect the normal USB cable to the Mac.

## Confirm the result

Run these read-only macOS commands manually:

```sh
ioreg -p IOUSB -l -w 0
system_profiler SPThunderboltDataType SPUSBDataType
diskutil list external
```

Record the USB identity, connection type, and any external disk name and capacity.
If an external disk appears, confirm its name and capacity against the installed device.
No disk or USB4 result is established by the patch build or flash comparison alone.

The USB diagnostic recognizes the local `260129_00_00_00` marker.
If the device exposes disk media, its capture guard refuses to detach the storage interface.
For a version-only read, run:

```sh
USB_DIAG_PYTHON="$(uv run /Users/jc/Programming/flamingo/firmware/diagnose_pdx_usb.py --print-python)"
sudo "$USB_DIAG_PYTHON" /Users/jc/Programming/flamingo/firmware/diagnose_pdx_usb.py \
  --detach-kernel-driver --version-only
```

Expected raw version: `26 01 29 00 00 00`.
This marker confirms execution of the patched image.
It does not establish that HDDPC remains ON after later firmware decisions.

For the full register and configuration snapshot, run:

```sh
sudo "$USB_DIAG_PYTHON" /Users/jc/Programming/flamingo/firmware/diagnose_pdx_usb.py \
  --detach-kernel-driver
```

The default snapshot sends no flash-programming or register-write commands.
The original vendor-read handler can change runtime timer controls.
For one optional SCSI readiness request, add `--probe-media`:

```sh
sudo "$USB_DIAG_PYTHON" /Users/jc/Programming/flamingo/firmware/diagnose_pdx_usb.py \
  --detach-kernel-driver --probe-media
```

This request can activate the firmware power sequence.
If the device reports ready, the diagnostic reads its capacity.
The diagnostic sends no disk-data write commands.

Measure the slot rails against board GND to confirm the physical power path:

| Point | Expected voltage for an enabled rail |
| --- | --- |
| `C134`, pin 1 | About 12V |
| `C135`, pin 1 | About 3.3V |
| `C136`, pin 1 | About 3.3V |

`C656` bit 5 reports the output latch. It does not measure voltage.
If `E795` bit 1 is set, CPU `2008` can still call the original OFF routine.
Other original shutdown and recovery paths also remain active.

### Inspect initialization after power stays ON

If HDDPC stays ON but the bridge reports no medium, read the focused initialization snapshot:

```sh
USB_DIAG_PYTHON="$(uv run /Users/jc/Programming/flamingo/firmware/diagnose_pdx_usb.py --print-python)"
sudo "$USB_DIAG_PYTHON" /Users/jc/Programming/flamingo/firmware/diagnose_pdx_usb.py \
  --detach-kernel-driver --initialization-only
```

This mode accepts the original version or the local version-`26` and version-`27` markers before it reads further state.
A complete capture uses 20 fixed E4 reads for 37 data bytes.
It reads controller-status inputs, recovery timers, counts, and configuration fields.
It sends no configuration-table read or SCSI readiness request.
The vendor E4 handler can still change runtime timer controls.
The snapshot contains sequential reads, so the values can change between commands.

CPU `E255` tests three conditions: `0B62 == 0`, `(B432 & 07) == 07`, and `E765` bit 1 set.
The diagnostic reports this firmware predicate without assigning an undocumented PCIe link state.
The saved `09A7` value alone does not establish whether command initialization ran.
The `0B2E` gate controls timer housekeeping.
A change to this field is not an established discovery fix.
Actual IDATA `6A` is separate from XDATA `006A` and is not read by this mode.

The [instruction evidence](../adt-re/src/discovery_status_evidence.json) records the source windows for these reads.
This host-side diagnostic update needs no firmware reflash.

## Restore the original ADT image

Return to the SPI programming arrangement.
Hold bridge `RST_N` low.
Run:

```sh
uv run /Users/jc/Programming/flamingo/firmware/program_flash.py \
  --port /dev/cu.usbmodem101 \
  --image '/Users/jc/Programming/flamingo/outputs/pdx-firmware-research-2026-12-08/firmware/AS_USB4_240129_00_00_00  PDX.bin' \
  --address 0x100 \
  --out-dir /Users/jc/Programming/flamingo/firmware/programming/adt-pdx-restore-1 \
  --unprotect --write
```

If `adt-pdx-restore-1` already exists, use a new output directory.
After the write, repeat the power-off, SPI-disconnection, reset-release, and cold-boot steps.
This restores the original ADT body and preserves the existing configuration bytes.

## Builder tests

Run:

```sh
python3.13 -m unittest discover \
  -s /Users/jc/Programming/flamingo/firmware/adt-patches \
  -p 'test_*.py'
```

These tests compare the actual initializer instructions across 256 initial register states.
They also check the image wrapper, version marker, unchanged shutdown instructions, and source guards.
They do not access hardware or establish board operation.
