# ADT PDX firmware reconstruction

This directory analyzes `AS_USB4_240129_00_00_00  PDX.bin` and reconstructs its recovered behavior as readable C.
ADT explicitly labels this image PDX. The other archived images remain outside the decompilation scope.

**Start with [src/main.c](src/main.c), at `firmware_main()`.**
The [readable source guide](src/README.md) traces reset, initialization, the polling loop, configuration, connection recovery, and flash programming.
These reviewed modules use named functions and fields, with explicit interfaces for unresolved device operations.
The full decompiler export is supporting evidence; it is not a completed human-readable reconstruction of every function.

Source SHA-256: `8b441038aeaeee522a2c1325e74902322f5fb2bb3294779635d55f24c2ab5982`.
The [package provenance](../adt-ut3g-package.provenance.json) identifies the original archive and download.

## Read the C

The [src/ directory](src/README.md) contains the readable reconstruction, including complete application and subsystem control-flow routines.
The [subsystem reference](src/reference/index.md) organizes all 1,690 discovered functions and labels unresolved bodies explicitly.
Renaming or regrouping those bodies does not establish their semantics.

The earlier `annotated/` modules remain as source evidence and independent verification fixtures.
They include fragments that the newer application and configuration modules now recover in full.

| File | Recovered behavior |
| --- | --- |
| [annotated/pdx_gpio.c](annotated/pdx_gpio.c) | GPIO masks, enable and disable paths, recovery counters, argument control |
| [annotated/pdx_config.c](annotated/pdx_config.c) | Configuration marker, checksum, bit extraction, shared exit |
| [annotated/pdx_updater.c](annotated/pdx_updater.c) | Update selectors, addresses, complete page driver, SPI commands, flash status polling, timer control |
| [annotated/pdx_memory.c](annotated/pdx_memory.c) | Generic and paged memory reads and writes, with distinct CODE, XDATA, and IDATA paths |
| [annotated/pdx.h](annotated/pdx.h) | Interfaces, register model, explicit unknown callees |
| [annotated/evidence.json](annotated/evidence.json) | Source instruction bytes and offsets for each reviewed function |
| [annotated/memory_evidence.json](annotated/memory_evidence.json) | Byte evidence for the four memory helpers |

The broader reconstruction is in [images/as_usb4_240129_00_00_00_pdx/](images/as_usb4_240129_00_00_00_pdx/).
Its [function index](images/as_usb4_240129_00_00_00_pdx/functions.csv) maps names to C files, CPU addresses, body offsets, and original file offsets.

| Result | Count |
| --- | ---: |
| Discovered functions and compiler routines with C exports | 1,690 |
| Decoded instruction bytes | 73,307 |
| Preserved bytes outside decoded instructions | 24,699 |
| Decompiler warnings, across 23 functions | 41 |
| Failed function decompilations | 0 |

The byte counts include padding and data. They do not measure semantic recovery of the original source.

| Export | Contents |
| --- | --- |
| `bank0/startup_and_vectors.c` | Reset and interrupt entries, early routines |
| `bank0/bank_calls.c` | Bank dispatchers and call trampolines |
| `bank0/code_*.c`, `bank1/code_*.c` | Discovered routines, grouped by CPU address page |
| `bank*/functions.json` | Function ranges, byte hashes, calls, data references, analysis warnings |
| `bank*/instructions.asm` | Instructions with CPU, body, and original file offsets |
| `bank*/switch_tables.json` | Confirmed compiler switch tables, case values, and branch targets |
| `strings.json` | ASCII candidates outside decoded instructions |
| `unclassified.c`, `unclassified.json` | Exact bytes outside decoded instructions, including data and possible undiscovered code |
| `manifest.json` | Source identity, bank layout, analysis settings, counts, limitations |

## Binary dependencies

The [dependency audit](dependencies.json) supports treating the 18 packaged binaries as alternative update images.
Each image has its own valid wrapper and both code banks.
All 156 explicit PDX bank-call targets resolve inside the PDX body.
The saved MPTool configurations select one main firmware file and disable the separate firmware options.
No archived firmware filename appears in the checked binary encodings.

This evidence does not establish complete runtime independence.
Hardware registers, boot ROM, and board configuration remain external dependencies.
The `_00_00_00` suffix alone does not establish PDX compatibility for the nine other images with that suffix.

## Bank layout

The file contains a four-byte little-endian body length, 98,006 body bytes, and a six-byte integrity trailer.
The trailer contains `A5`, the additive body checksum, and a little-endian CRC32.
All source hashes and integrity fields match the recorded vendor package.

| Region | Body offsets, exclusive end | CPU code addresses |
| --- | --- | --- |
| Shared code | `0x00000..0x08000` | `0x0000..0x7fff` in either view |
| Bank zero high region | `0x08000..0x0ff6b` | `0x8000..0xff6a` with bank zero selected |
| Bank one high region | `0x0ff6b..0x17ed6` | `0x8000..0xff6a` with bank one selected |

Original file offset equals body offset plus four.
For bank one high addresses, body offset equals CPU address plus `0x7f6b`.
SFR `0x96` selects the code bank.
The dispatchers at CPU `0x0300` and `0x0311` push return addresses and transfer control through `RET`.
These are intra-image calls, not references to another `.bin` file.

The [loader](tools/layout.py) validates these dispatcher bytes and the contiguous call table before analysis.
It also identifies the compiler helpers that interpret inline switch tables.
Only switch candidates with actual decoded `LCALL` instructions receive reconstructed branch successors.
The analysis disables automatic discovery of non-returning functions because that heuristic truncates valid generic-pointer helper calls in this firmware.

The layout agrees with the upstream [bank mapping correction](https://github.com/tinygrad/asm2464pd-firmware/blob/master/FIX_BANK1.md).
The source bytes and local target checks provide the evidence for this PDX reconstruction.

## Reproduce

Run these commands from the repository root. Python uses only the standard library.
The decompiler requires Ghidra and its supported Java runtime.
The recorded run uses Ghidra 12.2 and the `8051:BE:16:default` language.

```sh
python3 firmware/adt-re/tools/reconstruct.py
python3 firmware/adt-re/tools/check_dependencies.py
python3 firmware/adt-re/tools/verify.py --report firmware/adt-re/verification.json
python3 firmware/adt-re/annotated/verify.py
python3 firmware/adt-re/annotated/verify_memory.py
python3 firmware/adt-re/tools/verify_readable.py
```

For a different Ghidra installation, supply its installation directory:

```sh
python3 firmware/adt-re/tools/reconstruct.py --ghidra /path/to/ghidra
```

The reconstruction tool places settings, caches, logs, and temporary projects in a temporary task directory.
It prints that directory before analysis.
The saved C and metadata remain under this directory.
The commands use static analysis and host-memory tests. They do not access a board or run vendor firmware.

## Interpretation and limits

The [verification report](verification.json) checks source identity, instruction bytes, C data arrays, function ranges, and complete accounting of body bytes.
It also checks strict C11 syntax for the reviewed modules.
The annotated harness exercises selectors, register masks, counters, address arithmetic, and program paths with simulated memory.
The memory harness exercises all 256 pointer tags and checks the access space, page value, and page-reset order.
These checks establish traceability and internal consistency. They do not prove behavioral equivalence to the entire firmware.

The generated `bank*/code_*.c` files are Ghidra analysis pseudocode.
Original names, structures, and the custom register ABI are only partly recoverable.
Their inferred argument lists, pointer spaces, and return types need further review before implementation use.
The default processor model does not implement ASMedia memory paging through SFR `0x93`.
Generated C can therefore collapse distinct address spaces or move a memory access after the page-register reset.
The instruction listing preserves the original access order for those helpers.
The reviewed `pdx_memory.c` helpers preserve that order through explicit callbacks and leave physical page decoding to the caller.
Synthetic bank calls and indirect control flow can still produce warnings or incomplete C expressions.
Each function retains its warnings in `functions.json` and in the C comments.

The reviewed modules provide a host model of the recovered operations.
Unknown callees have explicit declarations rather than invented implementations.
The SPI driver uses explicit MMIO read and write bindings, so host tests can model controller completion and status changes.
Some functions deliberately describe only the instruction windows named in their comments.
GPIO-to-pin assignments and cold-boot behavior require separate hardware evidence.
This directory is a reverse-engineering reference, not a buildable replacement firmware.
