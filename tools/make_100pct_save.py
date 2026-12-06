#!/usr/bin/env python3
from __future__ import annotations
"""Generate or patch a valid 512-byte USA (AL7E) 100% EEPROM save file for LSW2 Native.

Format verified against func_02085fb8, func_02085e88, func_02087124, func_02063324,
and func_02063468:
  - 0x000..0x01F: 32-byte header ("LEGO000D", slot percents, slot studs, 16-bit negated sum)
  - 0x020..0x0BF: 160-byte Slot 0 (16-bit negated sum at +0x9E)
  - 0x0C0..0x15F: 160-byte Slot 1
  - 0x160..0x1FF: 160-byte Slot 2
"""

import argparse
import os
import struct
import sys

SAVE_SIZE = 0x200
HEADER_SIZE = 0x20
SLOT_SIZE = 0xA0

MAGIC_OCCUPIED = 0x88CC44FF
MAGIC_EMPTY = 0xFDDB597D
MAGIC_TAIL = 0x075BCD15
MAX_STUDS = 9_999_999

# Exact bitmask of all 80 non-hidden characters (data_020eedac[i].kind != 6)
# plus Custom 1-3 (IDs 73, 74, 75) so every Free Play grid slot is selectable.
UNLOCKED_CHARS_MASK = bytearray.fromhex("fffff7bfffdf7dfdff0ea0ff0f")
DEFAULT_CUSTOM_CHAR = bytes([0x08, 0x90, 0x41, 0xB2, 0xFA, 0x1A])


def seal_checksum16(block: bytearray) -> None:
    """Write negated 16-bit halfword sum to the final 2 bytes so sum == 0 mod 65536."""
    n = len(block)
    block[n - 2] = 0
    block[n - 1] = 0
    words = struct.unpack(f"<{n // 2}H", block)
    ck = (-sum(words)) & 0xFFFF
    struct.pack_into("<H", block, n - 2, ck)


def build_empty_slot() -> bytearray:
    slot = bytearray(SLOT_SIZE)
    struct.pack_into("<IHHB", slot, 0x00, MAGIC_EMPTY, 0x0064, 0x0064, 0x4A)
    seal_checksum16(slot)
    return slot


def build_100pct_slot() -> bytearray:
    slot = bytearray(SLOT_SIZE)
    # +0x00..+0x0B: slot summary record (func_02085e00)
    struct.pack_into("<IHHBB", slot, 0x00, MAGIC_OCCUPIED, 0x0064, 0x0064, 0x07, 0x00)
    # +0x0C..+0x13: studs counters (func_0208f0c8)
    struct.pack_into("<II", slot, 0x0C, MAX_STUDS, MAX_STUDS)
    # +0x14..+0x29: 22 bytes = 176 bits (16 levels x 10 minikits + 16 True Jedi)
    slot[0x14:0x2A] = b"\xFF" * 0x16
    # +0x2A..+0x3B: 3 default custom characters (18 bytes)
    slot[0x2A:0x3C] = DEFAULT_CUSTOM_CHAR * 3
    # +0x3C..+0x43: 8 bytes general flags (0)
    # +0x44..+0x50: 13 bytes unlocked characters (0x44CC)
    slot[0x44:0x51] = UNLOCKED_CHARS_MASK
    # +0x51..+0x5D: 13 bytes available-for-purchase characters (0x44DC = 0)
    # +0x5E..+0x7D: 32 bytes unlocked creator parts (250 bits: 0..249)
    slot[0x5E:0x7D] = b"\xFF" * 31
    slot[0x7D] = 0x03
    # +0x7E..+0x82: 5 bytes unlocked creator weapons/accessories (40 bits: 0..39)
    slot[0x7E:0x83] = b"\xFF" * 5
    # +0x83..+0x86: 4 bytes unlocked extras + hints (29 bits: 0..28)
    struct.pack_into("<I", slot, 0x83, 0x1FFFFFFF)
    # +0x87..+0x8A: 4 bytes enabled extras (0 so user can toggle extras freely)
    # +0x8B..+0x8D: 3 bytes unlocked levels/rooms (21 bits: 0..20)
    slot[0x8B:0x8E] = bytes([0xFF, 0xFF, 0x1F])
    # +0x8E..+0x90: 3 bytes completed levels (0..15 + bit 19 all-True-Jedi -> 222/221 = 100%)
    slot[0x8E:0x91] = bytes([0xFF, 0xFF, 0x08])
    # +0x91..+0x94: tail magic (123456789)
    struct.pack_into("<I", slot, 0x91, MAGIC_TAIL)
    seal_checksum16(slot)
    return slot


def build_default_header() -> bytearray:
    hdr = bytearray(HEADER_SIZE)
    hdr[0x00:0x08] = b"LEGO000D"
    hdr[0x08:0x0B] = bytes([0x80, 0x7F, 0x5F])
    seal_checksum16(hdr)
    return hdr


def write_100pct_slot(data: bytearray, slot_index: int) -> None:
    if not (0 <= slot_index < 3):
        raise ValueError(f"slot_index must be 0, 1, or 2 (got {slot_index})")
    hdr = bytearray(data[0:HEADER_SIZE])
    if hdr[0:8] != b"LEGO000D":
        hdr = build_default_header()
    hdr[0x0B + slot_index] = 100
    struct.pack_into("<I", hdr, 0x10 + slot_index * 4, MAX_STUDS)
    seal_checksum16(hdr)
    data[0:HEADER_SIZE] = hdr

    off = HEADER_SIZE + slot_index * SLOT_SIZE
    data[off:off + SLOT_SIZE] = build_100pct_slot()


def make_save(existing_path: str | None, slot_index: int) -> bytes:
    if existing_path and os.path.isfile(existing_path):
        raw = open(existing_path, "rb").read()
        if len(raw) == SAVE_SIZE and raw[0:8] == b"LEGO000D":
            data = bytearray(raw)
        else:
            data = bytearray(SAVE_SIZE)
            data[0:HEADER_SIZE] = build_default_header()
            for i in range(3):
                off = HEADER_SIZE + i * SLOT_SIZE
                data[off:off + SLOT_SIZE] = build_empty_slot()
    else:
        data = bytearray(SAVE_SIZE)
        data[0:HEADER_SIZE] = build_default_header()
        for i in range(3):
            off = HEADER_SIZE + i * SLOT_SIZE
            data[off:off + SLOT_SIZE] = build_empty_slot()

    write_100pct_slot(data, slot_index)
    return bytes(data)


def main() -> int:
    parser = argparse.ArgumentParser(description="Create or patch a 100% LSW2 DS (AL7E) save file.")
    parser.add_argument("output", help="Output .sav path (512 bytes)")
    parser.add_argument("--slot", type=int, default=1, choices=[1, 2, 3],
                        help="1-based save slot to populate with 100%% progress (default: 1)")
    parser.add_argument("--patch", metavar="EXISTING_SAV",
                        help="Preserve other slots from an existing AL7E.sav")
    args = parser.parse_args()

    out_bytes = make_save(args.patch, args.slot - 1)
    os.makedirs(os.path.dirname(os.path.abspath(args.output)), exist_ok=True)
    with open(args.output, "wb") as fp:
        fp.write(out_bytes)
    print(f"Wrote 100% save to {args.output} (slot {args.slot}, {len(out_bytes)} bytes)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
