#!/usr/bin/env python3
# /// script
# requires-python = ">=3.12"
# dependencies = ["spi-adapter==0.0.6"]
# ///
"""Probe a SPI wire with an AUX input's weak pulls. See firmware/README.md."""

from __future__ import annotations

import argparse
import sys
import time


def hold_seconds(value: str) -> float:
    seconds = float(value)
    if not 1 <= seconds <= 60:
        raise argparse.ArgumentTypeError("Use 1 through 60 seconds.")
    return seconds


def sample_pin(adapter, pin: int, seconds: float, clock_pin=None) -> list[bool]:
    samples = []
    count = max(5, round(seconds / 0.1))
    for _ in range(count):
        if clock_pin is not None and adapter.read_aux_pin(clock_pin) is not False:
            raise RuntimeError("CLK did not stay LOW. Stop the CS test and inspect the reset state.")
        level = adapter.read_aux_pin(pin)
        if level is None:
            raise RuntimeError("The adapter did not return an AUX input level.")
        samples.append(level)
        time.sleep(seconds / count)
    return samples


def probe(adapter, modes, *, pin: int, signal: str, seconds: float, clock_pin: int) -> int:
    is_cs = signal == "CS_N"
    clock_is_pulled_down = False

    def set_mode(aux_pin, mode):
        if not adapter.set_aux_pin_mode(aux_pin, mode):
            raise RuntimeError(f"Could not configure AUX{aux_pin} as {mode.name}.")

    try:
        # These are input modes only. Never use OUTPUT or an SPI transaction.
        set_mode(pin, modes.INPUT_PULLUP)
        if is_cs:
            if adapter.read_aux_pin(pin) is not True:
                raise RuntimeError("CS_N is not HIGH. Inspect the reset state and wiring before this test.")
            set_mode(clock_pin, modes.INPUT_PULLDOWN)
            clock_is_pulled_down = True
            time.sleep(0.1)
            if adapter.read_aux_pin(clock_pin) is not False:
                raise RuntimeError("The weak pull cannot hold CLK LOW. Do not continue the CS test.")

        observations = []
        for mode in (modes.INPUT_PULLUP, modes.INPUT_PULLDOWN):
            set_mode(pin, mode)
            time.sleep(0.1)
            print(f"{mode.name}: measure {signal} to board GND now ({seconds:g} seconds).", flush=True)
            samples = sample_pin(adapter, pin, seconds, clock_pin if is_cs else None)
            high_count = sum(samples)
            state = "HIGH" if all(samples) else "LOW" if not any(samples) else "MIXED"
            print(f"  Digital samples: {state} ({high_count}/{len(samples)} HIGH)", flush=True)
            observations.append(samples)

        if is_cs:
            print("MANUAL CHECK: the board's 10 kOhm pull-up makes the CS digital result inconclusive.")
            print("A voltage decrease with INPUT_PULLDOWN is consistent with a released CS line.")
            print("Little or no decrease needs investigation. Internal pull resistance is not calibrated.")
            print("These readings do not certify bus isolation. Record both meter voltages.")
            return 3

        if all(observations[0]) and not any(observations[1]):
            print(f"{signal} follows both weak pulls in the measured reset state.")
            print("This is a static screen. It does not rule out brief activity or establish full bus isolation.")
            return 0
        print(f"{signal} did not follow both pulls. Inspect the wiring, bias, and possible active drivers.")
        return 1
    finally:
        # The API has no input-without-pulls mode. Restore CS before changing CLK.
        def restore_pullup(aux_pin):
            try:
                if not adapter.set_aux_pin_mode(aux_pin, modes.INPUT_PULLUP):
                    print(f"Could not restore AUX{aux_pin} to INPUT_PULLUP.", file=sys.stderr)
                    return False
                return True
            except (OSError, RuntimeError, AssertionError):
                print(f"Could not restore AUX{aux_pin} to INPUT_PULLUP.", file=sys.stderr)
                return False

        restored = restore_pullup(pin)
        if is_cs and clock_is_pulled_down:
            try:
                cs_high = restored and adapter.read_aux_pin(pin) is True
            except (OSError, RuntimeError, AssertionError):
                cs_high = False
            if cs_high:
                restore_pullup(clock_pin)
            else:
                print(f"CS_N is uncertain. AUX{clock_pin} remains INPUT_PULLDOWN on CLK.", file=sys.stderr)
        print("AUX inputs retain weak pulls. Disconnect the AUX leads before SPI access or normal boot.", flush=True)


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(
        description="Probe SPI bus release with the adapter's weak AUX input pulls. No SPI commands are sent.",
        epilog="Read firmware/README.md before connecting the AUX probe.",
    )
    parser.add_argument("--port", required=True, help="Adapter serial port")
    parser.add_argument("--signal", required=True, choices=("CLK", "MOSI", "MISO", "CS_N"))
    parser.add_argument("--aux", type=int, choices=range(8), default=0, help="Probe AUX index / GPIO (default: 0)")
    parser.add_argument("--clock-aux", type=int, choices=range(8), default=1, help="CS test only: second AUX index wired to CLK (default: 1)")
    parser.add_argument("--seconds", type=hold_seconds, default=5.0, help="Hold each pull for meter readings (default: 5)")
    args = parser.parse_args(argv)
    if args.signal == "CS_N" and args.aux == args.clock_aux:
        parser.error("The CS probe and CLK connection need different AUX pins.")
    if sys.version_info < (3, 12):
        print("Use Python 3.12 or newer, or run this script with uv run.", file=sys.stderr)
        return 2

    try:
        from spi_adapter import AuxPinMode, SpiAdapter

        print("Setup: normal board power, common GND, bridge reset held LOW, adapter SPI signal leads disconnected.", flush=True)
        print("Meter: DC volts; black lead COM, red lead V/ohm. Use labeled header test points.", flush=True)
        print("Power off both boards before attaching or moving probes or wires.", flush=True)
        if args.signal == "CS_N":
            print(f"Connect GP{args.aux} to CS_N and GP{args.clock_aux} to CLK. Measure CS_N to GND.", flush=True)
        else:
            print(f"Connect GP{args.aux} to {args.signal} only. Confirm CS_N is HIGH with the meter.", flush=True)
        return probe(
            SpiAdapter(port=args.port), AuxPinMode,
            pin=args.aux, signal=args.signal, seconds=args.seconds, clock_pin=args.clock_aux,
        )
    except (ImportError, SyntaxError) as error:
        print(f"The adapter package could not load: {error}. Run this script with uv run.", file=sys.stderr)
        return 2
    except (OSError, RuntimeError, AssertionError) as error:
        print(f"Probe stopped: {error or type(error).__name__}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    try:
        sys.exit(main())
    except KeyboardInterrupt:
        sys.exit(130)
