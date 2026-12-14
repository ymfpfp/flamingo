# Readable PDX source

Start with [main.c](main.c), at `firmware_main()`.
This source rewrites the application flow into named functions, state fields, and register operations.
The reset path, configuration loader, flash driver, GPIO operations, and connection recovery also have reviewed C implementations.

```text
firmware_reset
  -> firmware_initialize_runtime
  -> firmware_main
       -> firmware_initialize
            -> gpio_initialize
            -> board_initialize
                 -> uart_initialize
                 -> configuration_load
       -> firmware_poll_once (repeats)
            -> enable sequence, auxiliary work, link transition, timers
            -> connection_poll_recovery
```

| Module | What to read |
| --- | --- |
| [main.c](main.c) | Boot order, interrupt boundaries, enable phases, event polling, timer dispatch |
| [startup.c](startup.c) | Reset, stack and bank setup, named USB descriptors and strings, runtime initializers |
| [board.c](board.c) | Complete board initialization sequence and its configuration-loader call |
| [configuration.c](configuration.c) | Defaults, three primary-copy attempts, three alternate-copy attempts, validation, field decoding, hardware policy |
| [connection.c](connection.c) | Recovery counters, power cycle, discovery, logical-to-physical port mapping, per-port phases, group completion |
| [controller.c](controller.c) | Byte-checked cold-boot leaves at `CE2F` and `DCED`, with exact register access order |
| [flash.c](flash.c) | Update addresses, SPI commands, chunked page programming, status polling, timers |
| [gpio.c](gpio.c) | Output initialization, enable and disable sequences, command handling |
| [uart.c](uart.c) | UART initialization recovered from CPU `E4E1`, with named registers and the original access order |
| [memory.c](memory.c) | Generic-pointer tags, separate address spaces, page-register access order |
| [platform.h](platform.h) | Names for observed RAM fields and registers, hardware-model bindings, unresolved operation interfaces |
| [services.json](services.json) | Original bank and CPU address for each unresolved service boundary |

The main loop now calls the recovered board and connection modules directly.
Board initialization calls `uart_initialize()` directly before it loads configuration.
The [UART evidence](uart_evidence.json) records the original instructions and register masks.
The hardware role of the UART setup bit at `CA2E` remains unresolved.
Hardware and unrecovered device operations use explicit interfaces.
Those declarations preserve unknown dependencies; they do not invent their implementations.
Names describe observed effects or call roles. They are not original vendor identifiers.

The complete configuration and connection routines include behaviors that raw decompilation misrepresents.
For example, a helper changes DPTR before two main-loop writes, and the connection routine returns its result in R7.
The source preserves those instruction effects.

## Verification

Run this command from the repository root:

```sh
python3 firmware/adt-re/tools/verify_readable.py
```

It checks strict C11 compilation, driver scenarios, original-instruction comparisons, and the complete reference inventory.
The instruction comparisons exercise recovered control flow with explicit traps for unresolved callees.
They do not establish the behavior inside those callees or validate physical hardware timing.
The [verification report](../readable-verification.json) records each comparison scope and result.

Each new recovered control-flow module has a corresponding `*_evidence.json` file.
The reviewed flash and memory modules retain their original evidence in [annotated/](../annotated/).
The readable versions use symbolic fields and public function names from this directory.

## Unresolved code

The [subsystem reference](reference/index.md) contains every discovered function, with consistent names and register symbols.
Its catalogue distinguishes reviewed names, exact instruction-pattern names, bank trampolines, and unresolved routines.
The unresolved bodies remain analysis pseudocode. They are not semantically recovered merely because their names or file locations changed.
Use this reference to trace a remaining dependency into its original instructions and byte evidence.

The reconstructed C models observed behavior and memory operations.
It does not reproduce the original compiler ABI or supply a complete flashable firmware build.
The static library below checks that the reviewed source compiles. A host or hardware port must provide its declared bindings.

The [SDCC target foundation](../ports/sdcc/README.md) now supplies physical page-zero RAM/MMIO and IE/IP bit bindings.
It compiles the reviewed modules and checks the emitted UART and memory-access instructions offline.
Reset, interrupt handlers, bank placement, paged-memory adapters, and unrecovered device routines remain required for a complete image.

```sh
cmake -S firmware/adt-re/src -B /private/tmp/pdx-readable-build
cmake --build /private/tmp/pdx-readable-build
```
