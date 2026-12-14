# SDCC target foundation

This port compiles the reviewed C modules for the PDX processor with physical memory and interrupt-bit bindings.
It does not yet produce a replacement bridge image.
Unrecovered services and device callbacks remain unresolved; the port supplies no empty implementations.

## Build and verify

Run:

```sh
make -C /Users/jc/Programming/flamingo/firmware/adt-re/ports/sdcc
```

The build uses SDCC, Python 3.13, and the host C compiler used by the recovery verifiers.
All target objects use `--stack-auto` and the same calling convention.
The `PDX_TARGET_SDCC` define selects physical bindings in the shared source header.
Host analysis builds retain their existing bindings.

| Output | Purpose |
| --- | --- |
| `build/objects/*.rel` | Reviewed modules and physical register-access backend compiled by SDCC |
| `build/checks/` | Linked compiler-test fixture and its offline verification report |
| `build/dependencies.json` | Current source dependencies and recovery milestones |

The linked fixture tests compiler output. It is not an image for the flash uploader.
The build opens no devices, reads no connected hardware, and sends no programming commands.

SDCC reports warning 291 for register-address enum values above its signed 16-bit integer range.
These constants use the compiler's extension for large enum values.
The binding checks include an address above `0x7FFF` to test the complete address width.

## Implemented bindings

| Source interface | Target operation |
| --- | --- |
| `RAM8(address)` | Volatile `__xdata` access at the supplied 16-bit address |
| `firmware_idata[index]` | Volatile `__idata` access, separate from XDATA |
| `register_read` / `register_write` | Physical page-zero XDATA access |
| Interrupt-enable and priority fields | Actual IE/IP bit operations at `AF`, `A8`, `AA`, `B8`, and `BA` |

Ordinary RAM and MMIO accesses require page register `SFR93` to be zero.
The paged-memory callbacks still need a hardware adapter that preserves the reviewed access order.
The source-built UART initializer is linked into the offline fixture through this backend.
Its accesses are compared with the original vendor instructions across varying initial register values.
The fixture also checks separate XDATA/IDATA access and the multi-argument SDCC calling convention.

## Recovered cold-boot routines

[controller.c](../../src/controller.c) now implements two complete leaves of the unresolved early startup routine at CPU `CDD7`:

| Original entry | Reviewed function | Verified effects |
| --- | --- | --- |
| `CE2F` | `controller_apply_early_register_setup` | Ordered register setup, including helper pointer changes and repeated writes |
| `DCED` | `controller_apply_mode_register` | Mode-dependent `E7E3` writes controlled by `0B36` bit 5 |

The [controller verifier](../../tools/verify_controller.py) compares C behavior against the original instructions.
Its checks include changing read values, all mode arguments, untouched state, and the complete access trace.
Physical meanings of unnamed registers remain unresolved.
Neither leaf replaces the complete `CDD7` routine.

## Remaining work

1. Finish cold-boot routine `CDD7`, using the recovered leaves and reviewing its remaining callees.
2. Recover the next board-setup boundaries at `5461` and `E004`.
3. Implement real reset, memory placement, bank calls, interrupt vectors, and register-saving handlers.
4. Bring up USB control requests and event handling before attempting PCIe discovery.
5. Recover connection discovery and the NVMe command/data path, then validate reads on hardware.

The [dependency inventory](bringup-status.json) records original targets and reviewed callsites.
It distinguishes service names, callback fields, and reference labels.
Those counts are not a completion percentage or a count of remaining functions.

Do not call the modeled `firmware_reset()` directly on hardware.
It describes stack changes through callbacks; changing the live stack inside that C frame would invalidate its return path.
Keep interrupts disabled until actual vectors and handlers exist.
Vendor IDATA state, including byte `0x6A`, must remain separate from compiler scratch space and the stack.
The compiler-test fixture uses a simulated caller stack and does not establish that final memory layout.

Until these pieces exist, keep the tested ADT binary patch as the board bring-up image.
