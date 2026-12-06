#!/usr/bin/env python3
"""Compare a native headless run with the same USA ROM in melonDS 1.1."""

import argparse
import bisect
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tempfile
import threading
import time

sys.dont_write_bytecode = True

ROOT = Path(__file__).resolve().parents[1]
REFERENCE_TOOLS = ROOT.parent / "lsw2port" / "tools"
REFERENCE_PARITY_OUT = ROOT.parent / "lsw2port" / "out" / "parity"
MAIN_RAM_BASE = 0x02000000
MAIN_RAM_END = 0x02400000
NATIVE_STACK_LO = 0x03000000
NATIVE_STACK_HI = 0x03010000
DTCM_STACK_LO = 0x027E0000
DTCM_STACK_HI = 0x027E4000
SCALE_ONE_VEC = b"\x00\x10\x00\x00\x00\x10\x00\x00\x00\x10\x00\x00"
EXPHEAP_HEADS = (0x0211EFA0, 0x0214EFA0, 0x02152FA0, 0x02158CF0)
ENTITY_VTABLES = frozenset((
    0x020FCC68, 0x020FCCC8, 0x020FCF28, 0x020FCF78, 0x020FCFB8,
    0x020FD020, 0x020FD0F0, 0x020FD220, 0x020FD260, 0x020FD330,
    0x020FD398, 0x020FD400, 0x020FD468, 0x020FD5A0, 0x020FD878,
    0x020FD9B0, 0x020FDB50,
))
PROP_VTABLES = frozenset((
    0x020FCFB8, 0x020FD260, 0x020FD330, 0x020FD398, 0x020FD400,
    0x020FD468, 0x020FD5A0, 0x020FD878, 0x020FD9B0, 0x020FDB50,
))
VOLUME_VTABLES = frozenset((0x020FF8A4, 0x020FF8D4, 0x020FF8EC))

# Narrow native-HLE SDK / NNS BSS ranges inside the static binary image where
# src/hle/ replaces the ROM's NitroSDK/NNS globals directly on host memory.
NATIVE_HLE_BSS_RANGES = (
    (0x02115400, 0x02117800, {"kind": "native_hle", "what": "NitroSDK OS/FS/CARD/PXI/MI/SND/TP BSS"}),
    (0x0211E400, 0x0211E700, {"kind": "native_hle", "what": "NNS G3D/Snd BSS"}),
)

_MELON_LOCK = threading.Lock()
_REFERENCE_MOD = None


def load_reference():
    """Import the sibling reference parity helpers read-only by path (no __pycache__)."""
    global _REFERENCE_MOD
    if _REFERENCE_MOD is not None:
        return _REFERENCE_MOD
    sys.dont_write_bytecode = True
    ref_dir = str(REFERENCE_TOOLS)
    if ref_dir not in sys.path:
        sys.path.insert(0, ref_dir)
    spec = importlib.util.spec_from_file_location(
        "lsw2port_reference_parity", REFERENCE_TOOLS / "parity.py"
    )
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    _REFERENCE_MOD = mod
    return mod


def file_sha1(path):
    h = hashlib.sha1()
    with open(path, "rb") as f:
        while True:
            chunk = f.read(1 << 20)
            if not chunk:
                break
            h.update(chunk)
    return h.hexdigest()


def warp_args(warp):
    if not warp:
        return []
    args = ["--warp", str(warp[0])]
    if warp[1] is not None:
        args += ["--warp-from", str(warp[1])]
    return args


def write_plan(plan_path, scenario):
    checkpoints = set(scenario.checkpoints)
    with Path(plan_path).open("w") as plan:
        for update in range(scenario.updates + 1):
            action = 2 if update == scenario.updates else int(update in checkpoints)
            print(scenario.mask_at(update), action, file=plan)


def run_native(native_exe, scenario, work, rom, warp=None, state_log=False, timeout=120):
    """Run lsw2-native-headless under a parity plan and return (native_dir, exit_code, log_text)."""
    native = Path(work) / "native"
    native.mkdir(parents=True, exist_ok=True)
    saves = Path(work) / "native-saves"
    shutil.rmtree(saves, ignore_errors=True)
    saves.mkdir(parents=True, exist_ok=True)
    write_plan(native / "plan.txt", scenario)
    command = [str(Path(native_exe).resolve()), "--parity", str(native), "--savedir", str(saves)]
    command += warp_args(warp)
    if state_log and not warp:
        command.append("--state-log")
    log_path = Path(work) / "native.log"
    with log_path.open("w") as log:
        result = subprocess.run(
            command,
            env=dict(os.environ, LSW2_ROM=str(rom)),
            stdout=log,
            stderr=subprocess.STDOUT,
            timeout=timeout,
        )
    log_text = log_path.read_text(errors="replace")
    if result.returncode:
        print(f"Native process exited with status {result.returncode}", file=sys.stderr)
        print(log_text, end="", file=sys.stderr)
    return native, result.returncode, log_text


def cached_melon_dir(reference, scenario, checkpoints, rom_sha1, warp=None):
    """Return read-only cached melonDS 1.1 checkpoint directory if all metadata and dumps match."""
    tag = scenario.name + reference.warp_tag(warp)
    d = REFERENCE_PARITY_OUT / tag / "melon"
    meta_path = d / "meta.json"
    if not meta_path.is_file():
        return None
    try:
        meta = json.loads(meta_path.read_text())
    except (OSError, json.JSONDecodeError):
        return None
    want_warp = list(warp) if warp else None
    if (
        meta.get("scenario") != scenario.digest()
        or meta.get("melonds") != "1.1"
        or meta.get("rtc") != reference.RTC_ARG
        or meta.get("rom_sha1") != rom_sha1
        or meta.get("warp") != want_warp
    ):
        return None
    expected = sum(size for _, _, size in reference.REGIONS)
    for u in checkpoints:
        p = d / f"{u:07d}.bin"
        if not p.is_file() or p.stat().st_size != expected:
            return None
    return d


def capture_melon_temp(reference, scenario, work, rom, checkpoints, port=3340, timeout=120, warp=None):
    """Run isolated melonDS 1.1 into work/melon (never touching ../lsw2port/out)."""
    import melonds

    melon_dir = Path(work) / "melon"
    melon_dir.mkdir(parents=True, exist_ok=True)
    with _MELON_LOCK:
        melonds.LOCAL = Path(work) / "melonds"
        info = melonds.source_app() / "Contents" / "Info.plist"
        version = subprocess.check_output(
            ["/usr/libexec/PlistBuddy", "-c", "Print CFBundleShortVersionString", str(info)],
            text=True,
        ).strip()
        if version != "1.1":
            raise RuntimeError(f"expected melonDS 1.1, found {version}")
        want = set(checkpoints)
        target = warp[0] if warp else None
        warped = False
        melon = melonds.Melon(rom, port=port, log=Path(work) / "melon.log")
        try:
            melon.__enter__()
            gdb = melon.gdb
            pad_register = {reference.PAD_SINGLE: 1, reference.PAD_MULTI: 4}
            breaks = {reference.SYNC_FN, *pad_register, *reference.RTC_FNS}
            if warp:
                breaks.add(reference.FACTORY)
            for address in sorted(breaks):
                gdb.bp_add(address)
            update = -1
            mask = 0
            pending_rtc = {}
            max_ckpt = max(checkpoints)
            while True:
                gdb.cont_async()
                gdb.wait_stop(timeout)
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
                    if update in want:
                        counter = gdb.u32(reference.UPDATE_COUNTER)
                        if counter != update:
                            raise RuntimeError(f"melonDS update {update}, game counter {counter}")
                        data = b"".join(gdb.read(base, size) for _, base, size in reference.REGIONS)
                        (melon_dir / f"{update:07d}.bin").write_bytes(data)
                    if update >= max_ckpt:
                        break
                elif pc in pad_register:
                    if mask:
                        register = pad_register[pc]
                        gdb.set_reg(register, gdb.reg(register) | mask)
                elif pc in reference.RTC_FNS:
                    reference.rtc_hle(gdb, pc, pending_rtc)
                elif warp and pc == reference.FACTORY:
                    if target is not None and gdb.reg(1) == reference.LEVEL_STATE:
                        slot = gdb.reg(3)
                        cond = (slot == warp[1]) if warp[1] is not None else (slot not in reference.HUB_SLOTS)
                        if slot < 74 and cond:
                            gdb.set_reg(3, target)
                            target = None
                            warped = True
                else:
                    raise RuntimeError(f"unexpected melonDS stop at 0x{pc:08X}")
            if warp and not warped:
                raise RuntimeError(f"melonDS warp to slot {warp[0]} never fired")
        finally:
            melon.close()
    return melon_dir


def is_stack_ptr_diff(reference, native, melon, lo, hi):
    """True when [lo, hi] is inside one 4-byte word holding scratch stack vs DTCM stack VA."""
    if lo < MAIN_RAM_BASE or hi >= MAIN_RAM_END:
        return False
    w = lo & ~3
    if (hi & ~3) != w:
        return False
    nw_b = reference.read_at(native, w, 4)
    mw_b = reference.read_at(melon, w, 4)
    if len(nw_b) != 4 or len(mw_b) != 4:
        return False
    nw = struct.unpack("<I", nw_b)[0]
    mw = struct.unpack("<I", mw_b)[0]
    return (NATIVE_STACK_LO <= nw < NATIVE_STACK_HI) and (DTCM_STACK_LO <= mw < DTCM_STACK_HI)


def _walk_expheap_list(reference, dump, head_va, start_va, end_va, magic):
    """Return {payload_va: (size, hdr_16bytes)} for one ExpHeap circular/null-terminated list."""
    out = {}
    head_b = reference.read_at(dump, head_va, 4)
    if len(head_b) != 4:
        return out
    cur = struct.unpack("<I", head_b)[0]
    visited = set()
    while cur != 0 and cur not in visited and len(visited) < 16384:
        visited.add(cur)
        if cur < start_va or cur + 0x10 > end_va:
            break
        hdr = reference.read_at(dump, cur, 0x10)
        if len(hdr) != 0x10 or hdr[:2] != magic:
            break
        size, _prev_va, next_va = struct.unpack_from("<III", hdr, 4)
        payload = cur + 0x10
        if payload + size > end_va:
            break
        out[payload] = (size, hdr)
        cur = next_va
    return out


def _index_expheaps(reference, native, melon):
    """Index ExpHeap used ('DU') and free ('RF') blocks identical in location and header on both sides."""
    used_blocks = []
    free_blocks = []
    for heap in EXPHEAP_HEADS:
        hn = reference.read_at(native, heap, 0x38)
        hm = reference.read_at(melon, heap, 0x38)
        if len(hn) != 0x38 or len(hm) != 0x38:
            continue
        if hn[:4] != b"HPXE" or hm[:4] != b"HPXE":
            continue
        start_n, end_n = struct.unpack_from("<II", hn, 0x18)
        start_m, end_m = struct.unpack_from("<II", hm, 0x18)
        if start_n != start_m or end_n != end_m or start_n < MAIN_RAM_BASE or end_n > MAIN_RAM_END:
            continue
        used_n = _walk_expheap_list(reference, native, heap + 0x2C, start_n, end_n, b"DU")
        used_m = _walk_expheap_list(reference, melon, heap + 0x2C, start_m, end_m, b"DU")
        for base, (sz_n, hdr_n) in used_n.items():
            m = used_m.get(base)
            if m is not None and m[0] == sz_n and m[1] == hdr_n:
                used_blocks.append((base, base + sz_n, sz_n))
        free_n = _walk_expheap_list(reference, native, heap + 0x24, start_n, end_n, b"RF")
        free_m = _walk_expheap_list(reference, melon, heap + 0x24, start_m, end_m, b"RF")
        for base, (sz_n, hdr_n) in free_n.items():
            m = free_m.get(base)
            if m is not None and m[0] == sz_n and m[1] == hdr_n:
                free_blocks.append((base, base + sz_n, sz_n))
    used_blocks.sort()
    free_blocks.sort()
    used_starts = [b[0] for b in used_blocks]
    free_starts = [b[0] for b in free_blocks]
    return (used_blocks, used_starts, free_blocks, free_starts)


def _find_block(blocks, starts, lo, hi):
    """Return (base, size) if [lo, hi] falls strictly inside one indexed block payload, else None."""
    idx = bisect.bisect_right(starts, lo) - 1
    if idx >= 0:
        base, end, size = blocks[idx]
        if base <= lo and hi < end:
            return (base, size)
    return None


def is_struct_residue(reference, native, melon, lo, hi, heap_index=None):
    """Narrow structural verifier for known uninitialized ARM9 padding and dead free-block payloads."""
    if lo < MAIN_RAM_BASE or hi >= MAIN_RAM_END:
        return False
    if heap_index is None:
        heap_index = _index_expheaps(reference, native, melon)
    used_blocks, used_starts, free_blocks, free_starts = heap_index

    # Rule 0 (checked before any(nb)): payload inside an identical ExpHeap 'RF' free block.
    if _find_block(free_blocks, free_starts, lo, hi) is not None:
        return True

    length = hi - lo + 1
    nb = reference.read_at(native, lo, length)
    mb = reference.read_at(melon, lo, length)
    if len(nb) != length or len(mb) != length:
        return False

    ub = _find_block(used_blocks, used_starts, lo, hi)

    # Rule 1 (checked before any(nb)): func_0205b01c.c sz=0x0c cache entry leaves +0x0b bits 1..7 uninitialized.
    if ub is not None:
        base, size = ub
        if size == 0x0C and lo == hi == base + 0x0B:
            if ((nb[0] & 0xFE) == 0 and (nb[0] & 1) == (mb[0] & 1)
                    and reference.read_at(native, base, 0x0B) == reference.read_at(melon, base, 0x0B)):
                return True

    if any(nb):
        return False

    # 1. Transform (0x48B) dirty matrix +0x00..+0x23 when +0x44 == 1 and pos/scale/rot match.
    if length <= 0x24:
        start_aligned = max(MAIN_RAM_BASE, (lo - 0x23 + 3) & ~3)
        for base in range(start_aligned, lo + 1, 4):
            if hi >= base + 0x24:
                continue
            nf = reference.read_at(native, base + 0x44, 2)
            mf = reference.read_at(melon, base + 0x44, 2)
            if len(nf) == 2 and nf == mf and nf[0] == 1 and nf[1] in (0, 1):
                if reference.read_at(native, base + 0x24, 0x1E) == reference.read_at(melon, base + 0x24, 0x1E):
                    return True

    # 2. Transform (0x48B) +0x42..+0x43 (between u16 rot[3] and flags) or +0x46..+0x47 (2B tail pad).
    if length <= 2:
        for base in (lo - 0x42, lo - 0x46):
            if base >= MAIN_RAM_BASE and (base & 3) == 0 and hi <= base + (lo - base) + 1:
                nf = reference.read_at(native, base + 0x44, 2)
                mf = reference.read_at(melon, base + 0x44, 2)
                if len(nf) == 2 and nf == mf and nf[0] in (0, 1) and nf[1] in (0, 1):
                    if reference.read_at(native, base + 0x24, 0x1E) == reference.read_at(melon, base + 0x24, 0x1E):
                        return True

    # 3. 2-byte alignment padding immediately preceding fx32 (1.0, 1.0, 1.0) scale vector.
    if length <= 2:
        aligned = lo & ~1
        if hi <= aligned + 1:
            tail_n = reference.read_at(native, aligned + 2, 12)
            tail_m = reference.read_at(melon, aligned + 2, 12)
            if tail_n == SCALE_ONE_VEC and tail_m == SCALE_ONE_VEC:
                return True

    # 4. Sprite/element (vtable 0x020fd0f0 / base 0x020fcc68, 0x80B) uninitialized +0x74..+0x77 /
    # +0x7a..+0x7b holes skipped by func_0201ab20 / func_0201abbc.
    if length <= 4:
        for base in ((lo & ~3) - 0x74, (lo & ~3) - 0x78):
            if base >= MAIN_RAM_BASE:
                vt_n = reference.read_at(native, base, 4)
                vt_m = reference.read_at(melon, base, 4)
                if vt_n == vt_m and vt_n in (b"\xf0\xd0\x0f\x02", b"\x68\xcc\x0f\x02"):
                    if (base + 0x74 <= lo <= hi < base + 0x78) or (base + 0x7A <= lo <= hi < base + 0x7C):
                        return True

    # 5. Unaligned 2-byte struct padding at (lo & 3) == 2 right before matching 4-byte field + 'DU'/'RF'.
    if length <= 2 and (lo & 3) == 2 and hi <= lo + 1:
        after_n = reference.read_at(native, lo + 2, 16)
        after_m = reference.read_at(melon, lo + 2, 16)
        if len(after_n) >= 12 and after_n[:12] == after_m[:12]:
            for k in (8, 12):
                if after_n[k : k + 2] in (b"DU", b"RF"):
                    return True

    if ub is not None:
        base, size = ub
        rlo = lo - base
        rhi = hi - base
        vt_n = reference.read_at(native, base, 4)
        vt_m = reference.read_at(melon, base, 4)
        if vt_n == vt_m and len(vt_n) == 4:
            vt = struct.unpack("<I", vt_n)[0]
            # Rule 6: Entity / Prop / NPC / Player hierarchy padding and inactive arrays.
            if vt in ENTITY_VTABLES:
                if size >= 0xD4:
                    if rlo == rhi == 0x43 or (0x8A <= rlo <= rhi <= 0x8B):
                        return True
                    if (0x8A <= rlo <= rhi <= 0xAF
                            and reference.read_at(native, base + 0xD0, 1) == b"\x01"
                            and reference.read_at(melon, base + 0xD0, 1) == b"\x01"
                            and reference.read_at(native, base + 0xB0, 0x1E)
                            == reference.read_at(melon, base + 0xB0, 0x1E)):
                        return True
                if size >= 0x1BC:
                    if (0xEE <= rlo <= rhi <= 0xEF
                            or 0x1B0 <= rlo <= rhi <= 0x1B1
                            or rlo == rhi == 0x1B3):
                        return True
                if vt in PROP_VTABLES and size >= 0x1E0:
                    if rlo == rhi == 0x1BD or (0x1C2 <= rlo <= rhi <= 0x1C3) or rlo == rhi == 0x1DD:
                        return True
                    if vt == 0x020FCFB8 and size == 0x218 and 0x216 <= rlo <= rhi <= 0x217:
                        return True
                    if vt in (0x020FD398, 0x020FD400) and size == 0x220 and 0x219 <= rlo <= rhi <= 0x21B:
                        return True
                if (vt == 0x020FCCC8 and size == 0x6F8) or (vt == 0x020FCF28 and size == 0x834):
                    if rlo == rhi == 0x65F or (0x6C5 <= rlo <= rhi <= 0x6C7):
                        return True
                if vt == 0x020FCF28 and size == 0x834:
                    if (0x60C <= rlo <= rhi <= 0x65B
                            and reference.read_at(native, base + 0x65C, 2) == b"\x00\x00"
                            and reference.read_at(melon, base + 0x65C, 2) == b"\x00\x00"):
                        return True
                    if 0x6F5 <= rlo <= rhi <= 0x6F7:
                        return True
                    if 0x6F8 <= rlo <= rhi <= 0x7FB:
                        cn_b = reference.read_at(native, base + 0x7FC, 4)
                        cm_b = reference.read_at(melon, base + 0x7FC, 4)
                        if len(cn_b) == 4 and cn_b == cm_b:
                            cnt = struct.unpack("<I", cn_b)[0]
                            if cnt <= 32 and rlo >= 0x6F8 + cnt * 8:
                                return True

            # Rule 7: Volume / Trigger hierarchy padding.
            if vt in VOLUME_VTABLES:
                if 0x22 <= rlo <= rhi <= 0x23:
                    return True
                if vt == 0x020FF8A4 and size == 0x34 and rlo == rhi == 0x33:
                    return True
                if vt == 0x020FF8D4 and size == 0x34 and 0x31 <= rlo <= rhi <= 0x33:
                    return True
                if vt == 0x020FF8EC and size == 0x3C and rlo == rhi == 0x3B:
                    return True

        # Rule 8: Small no-vtable structs where every non-padding byte matches bit-for-bit.
        if (size == 0x0C and 0x0A <= rlo <= rhi <= 0x0B
                and reference.read_at(native, base, 0x0A) == reference.read_at(melon, base, 0x0A)):
            return True
        if (size == 0x20 and ((0x0E <= rlo <= rhi <= 0x0F) or (0x1E <= rlo <= rhi <= 0x1F))
                and reference.read_at(native, base, 0x0E) == reference.read_at(melon, base, 0x0E)
                and reference.read_at(native, base + 0x10, 0x0E) == reference.read_at(melon, base + 0x10, 0x0E)):
            return True
        if (size == 0x28 and 0x26 <= rlo <= rhi <= 0x27
                and reference.read_at(native, base, 0x26) == reference.read_at(melon, base, 0x26)):
            return True

    return False


def excluded_ranges_for(reference, scenario, update, native, melon, exclusions):
    """Build combined exclusion list for one checkpoint."""
    ranges = reference.static_at(exclusions, update, scenario.name)
    ranges += reference.dynamic_ranges(scenario, update, native, melon, exclusions)
    if scenario.name == "boot-menu":
        # Native uses synchronous HLE audio timing (src/hle/ds_snd.c), so sound
        # command timing also differs on boot-menu (same ranges already excluded
        # for first_level/warp_* in exclusions.json).
        for lo, hi, entry in exclusions[0]:
            if entry.get("kind") == "sound":
                ranges.append((lo, hi, entry))
        ranges += reference.pointer_ranges(native, exclusions, "first_level")
        if melon is not None:
            ranges += reference.pointer_ranges(melon, exclusions, "first_level")
    ranges.extend(NATIVE_HLE_BSS_RANGES)
    return ranges


def compare_checkpoint(reference, scenario, update, native, melon, exclusions, verbose=True):
    """Compare one native dump vs melonDS dump with narrow exclusions and residue filters."""
    expected = sum(size for _, _, size in reference.REGIONS)
    if len(native) != expected or len(melon) != expected:
        raise RuntimeError(f"incomplete memory capture at update {update}")
    ranges = excluded_ranges_for(reference, scenario, update, native, melon, exclusions)
    nat_masked = reference.mask_dump(native, ranges)
    mel_masked = reference.mask_dump(melon, ranges)
    raw_diffs = reference.diff_ranges(nat_masked, mel_masked, gap=0)
    heap_index = _index_expheaps(reference, native, melon) if raw_diffs else None
    bad = []
    for lo, hi in raw_diffs:
        if is_stack_ptr_diff(reference, native, melon, lo, hi):
            continue
        if is_struct_residue(reference, native, melon, lo, hi, heap_index=heap_index):
            continue
        bad.append((lo, hi))
    if not bad:
        return True, []
    if verbose:
        print(f"FAIL at checkpoint {update}, {len(bad)} differing range(s)")
        for lo, hi in bad[:5]:
            width = min(hi - lo + 1, 8)
            print(f"  0x{lo:08X}–0x{hi:08X} ({hi - lo + 1}B): "
                  f"native={reference.read_at(native, lo, width).hex()} "
                  f"melonDS={reference.read_at(melon, lo, width).hex()}")
    return False, bad


def run(args, work):
    reference = load_reference()
    rom, config = reference.build_mod.rom_path(os.environ["LSW2_ROM"])
    reference.build_mod.check_rom(rom, config)
    rom_sha1 = config.get("rom_sha1") or file_sha1(rom)

    scenario = reference.Scenario(args.scenario)
    at = [int(x) for x in args.at.split(",")] if args.at else None
    scenario.override(updates=args.updates, at=at)
    warp = (args.warp, args.warp_from) if args.warp is not None else None

    native_dir, status, _log = run_native(
        args.native, scenario, work, rom, warp=warp, timeout=args.timeout
    )
    checkpoints = [u for u in scenario.checkpoints if (native_dir / f"{u:07d}.bin").is_file()]
    if status or len(checkpoints) != len(scenario.checkpoints):
        print(f"Matched {len(checkpoints)}/{len(scenario.checkpoints)} checkpoints", file=sys.stderr)
        return 1

    melon_dir = None if args.fresh else cached_melon_dir(reference, scenario, checkpoints, rom_sha1, warp=warp)
    source = "cached melonDS 1.1"
    if melon_dir is None:
        source = "live melonDS 1.1"
        melon_dir = capture_melon_temp(
            reference, scenario, work, rom, checkpoints,
            port=args.melon_port, timeout=args.timeout, warp=warp,
        )

    exclusions = reference.load_exclusions()
    for u in checkpoints:
        nat = (native_dir / f"{u:07d}.bin").read_bytes()
        mel = (melon_dir / f"{u:07d}.bin").read_bytes()
        ok, _ = compare_checkpoint(reference, scenario, u, nat, mel, exclusions, verbose=True)
        if not ok:
            return 1

    print(f"PASS {scenario.name}{reference.warp_tag(warp)}: {len(checkpoints)} checkpoints ({source})")
    return 0


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("scenario", help="name of a scenario in the reference repository")
    parser.add_argument("--native", type=Path, default=ROOT / "build" / "lsw2-native-headless")
    parser.add_argument("--updates", type=int, help="override the final update")
    parser.add_argument("--at", help="comma-separated list of checkpoint updates")
    parser.add_argument("--warp", type=int, help="level slot 0..73 to warp into")
    parser.add_argument("--warp-from", type=int, help="source slot to replace with --warp")
    parser.add_argument("--fresh", action="store_true", help="ignore cached refs and run melonDS into a temp dir")
    parser.add_argument("--melon-port", type=int, default=3340)
    parser.add_argument("--timeout", type=float, default=120, help="seconds for native run or emulator stop")
    parser.add_argument("--keep", action="store_true", help="keep checkpoints and logs in a temporary directory")
    args = parser.parse_args()
    if args.updates is not None and args.updates < 0:
        parser.error("--updates must be nonnegative")
    if args.warp is not None and not 0 <= args.warp < 74:
        parser.error("--warp must be 0..73")
    if args.warp_from is not None and (args.warp is None or not 0 <= args.warp_from < 74):
        parser.error("--warp-from requires --warp and must be 0..73")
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
