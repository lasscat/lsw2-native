#!/usr/bin/env python3
"""Compare a native headless run with the same USA ROM in melonDS 1.1."""

import argparse
from pathlib import Path
import os
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
REFERENCE_TOOLS = ROOT.parent / "lsw2port" / "tools"


def run_native(args, scenario, work, rom):
    native = work / "native"
    native.mkdir()
    saves = work / "native-saves"
    saves.mkdir()
    checkpoints = set(scenario.checkpoints)
    with (native / "plan.txt").open("w") as plan:
        for update in range(scenario.updates + 1):
            action = 2 if update == scenario.updates else int(update in checkpoints)
            print(scenario.mask_at(update), action, file=plan)
    command = [str(args.native.resolve()), "--parity", str(native), "--savedir", str(saves)]
    with (work / "native.log").open("w") as log:
        result = subprocess.run(command, env=dict(os.environ, LSW2_ROM=str(rom)),
                                stdout=log, stderr=subprocess.STDOUT, timeout=args.timeout)
    if result.returncode:
        print(f"Native process exited with status {result.returncode}", file=sys.stderr)
        print((work / "native.log").read_text(), end="", file=sys.stderr)
    return native, result.returncode


def compare(reference, update, native, melon, work, keep):
    expected = sum(size for _, _, size in reference.REGIONS)
    if len(native) != expected or len(melon) != expected:
        raise RuntimeError(f"incomplete memory capture at update {update}")
    if keep:
        (work / f"melon-{update:07d}.bin").write_bytes(melon)
    if native == melon:
        return True
    lo, hi = reference.diff_ranges(native, melon, gap=0)[0]
    width = min(hi - lo + 1, 8)
    print(f"FAIL at checkpoint {update}, first differing range 0x{lo:08X}–0x{hi:08X} (inclusive)")
    print(f"  native {reference.read_at(native, lo, width).hex()}")
    print(f"  melonDS {reference.read_at(melon, lo, width).hex()}")
    return False


def compare_melon(args, reference, scenario, work, rom, native, checkpoints):
    import melonds

    melonds.LOCAL = work / "melonds"
    info = melonds.source_app() / "Contents" / "Info.plist"
    version = subprocess.check_output(
        ["/usr/libexec/PlistBuddy", "-c", "Print CFBundleShortVersionString", str(info)], text=True
    ).strip()
    if version != "1.1":
        raise RuntimeError(f"expected melonDS 1.1, found {version}")
    melon = melonds.Melon(rom, port=args.melon_port, log=work / "melon.log")
    # Melon.__enter__ can fail during the RSP handshake after launching the app.
    try:
        melon.__enter__()
        gdb = melon.gdb
        pad_register = {reference.PAD_SINGLE: 1, reference.PAD_MULTI: 4}
        breaks = {reference.SYNC_FN, *pad_register, *reference.RTC_FNS}
        for address in sorted(breaks):
            gdb.bp_add(address)
        update = -1
        mask = 0
        pending_rtc = {}
        while True:
            gdb.cont_async()
            gdb.wait_stop(args.timeout)
            pc = gdb.reg(15)
            if pc in pending_rtc:
                gdb.set_reg(0, 0)
                pending_rtc[pc] -= 1
                if not pending_rtc[pc]:
                    del pending_rtc[pc]
                    gdb.bp_del(pc)
                if pc not in breaks:
                    continue
            if pc == reference.SYNC_FN:
                update += 1
                mask = scenario.mask_at(update)
                if update in checkpoints:
                    counter = gdb.u32(reference.UPDATE_COUNTER)
                    if counter != update:
                        raise RuntimeError(f"melonDS update {update}, game counter {counter}")
                    data = b"".join(gdb.read(base, size) for _, base, size in reference.REGIONS)
                    if not compare(reference, update, (native / f"{update:07d}.bin").read_bytes(),
                                   data, work, args.keep):
                        return False
                if update == max(checkpoints):
                    return True
            elif pc in pad_register:
                if mask:
                    register = pad_register[pc]
                    gdb.set_reg(register, gdb.reg(register) | mask)
            elif pc in reference.RTC_FNS:
                reference.rtc_hle(gdb, pc, pending_rtc)
            else:
                raise RuntimeError(f"unexpected melonDS stop at 0x{pc:08X}")
    finally:
        melon.close()


def run(args, work):
    # Read the sibling's scenario parser and isolated melonDS/RSP tooling.
    # Disable bytecode output before importing any sibling code.
    sys.dont_write_bytecode = True
    sys.path.insert(0, str(REFERENCE_TOOLS))
    import parity as reference

    rom, config = reference.build_mod.rom_path(os.environ["LSW2_ROM"])
    reference.build_mod.check_rom(rom, config)
    scenario = reference.Scenario(args.scenario)
    scenario.override(updates=args.updates)
    native, status = run_native(args, scenario, work, rom)
    checkpoints = {update for update in scenario.checkpoints if (native / f"{update:07d}.bin").is_file()}
    if not checkpoints:
        print("No native update checkpoint is available", file=sys.stderr)
        return 1
    if not compare_melon(args, reference, scenario, work, rom, native, checkpoints):
        return 1
    if status or len(checkpoints) != len(scenario.checkpoints):
        print(f"Matched {len(checkpoints)}/{len(scenario.checkpoints)} checkpoints", file=sys.stderr)
        return 1
    print(f"PASS {scenario.name}: {len(checkpoints)} checkpoints")
    return 0


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("scenario", help="name of a scenario in the reference repository")
    parser.add_argument("--native", type=Path, default=ROOT / "build" / "lsw2-native-headless")
    parser.add_argument("--updates", type=int, help="override the final update")
    parser.add_argument("--melon-port", type=int, default=3340)
    parser.add_argument("--timeout", type=float, default=60, help="seconds for native run or emulator stop")
    parser.add_argument("--keep", action="store_true", help="keep checkpoints and logs in a temporary directory")
    args = parser.parse_args()
    if args.updates is not None and args.updates < 0:
        parser.error("--updates must be nonnegative")
    if not 0 < args.melon_port < 65535 or args.timeout <= 0:
        parser.error("invalid melonDS port or timeout")
    if not os.environ.get("LSW2_ROM"):
        parser.error("set LSW2_ROM to the owner's USA ROM")
    try:
        if args.keep:
            work = Path(tempfile.mkdtemp(prefix="lsw2-parity-"))
            print(f"Parity output in {work}", flush=True)
            return run(args, work)
        with tempfile.TemporaryDirectory(prefix="lsw2-parity-") as path:
            return run(args, Path(path))
    except (OSError, RuntimeError, subprocess.SubprocessError) as exc:
        print(f"Parity run failed: {exc}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
