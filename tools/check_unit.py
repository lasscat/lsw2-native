#!/usr/bin/env python3
"""Strict single-TU compile + policy lint verification gate for lsw2-native.

Usage:
  python3 tools/check_unit.py <func_name> [<func_name> ...]
  python3 tools/check_unit.py --file src/game/func_02001778.c
  python3 tools/check_unit.py --all [--fail-list work/wave_a_failed.txt]

Exits 0 iff every checked unit passes BOTH policy lint AND strict clang compile.
"""
from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path

NATIVE_ROOT = Path(__file__).resolve().parent.parent
INCLUDE_DIR = NATIVE_ROOT / "include"
GAME_DIR = NATIVE_ROOT / "src" / "game"

C_FLAGS = [
    "clang",
    "-std=c11",
    "-fsyntax-only",
    f"-I{INCLUDE_DIR}",
    "-Wall",
    "-Wextra",
    "-Wno-unused-parameter",
    "-Wno-sign-compare",
    "-Werror=implicit-function-declaration",
    "-Werror=int-conversion",
    "-Werror=incompatible-pointer-types",
    "-Werror=pointer-to-int-cast",
    "-Werror=int-to-pointer-cast",
    "-Werror=return-type",
]

CXX_FLAGS = [
    "clang++",
    "-std=c++17",
    "-fsyntax-only",
    f"-I{INCLUDE_DIR}",
    "-Wall",
    "-Wextra",
    "-Wno-unused-parameter",
    "-Wno-sign-compare",
    "-Werror=pointer-to-int-cast",
    "-Werror=int-to-pointer-cast",
    "-Werror=return-type",
]


def strip_comments_and_strings(text: str) -> str:
    """Remove C/C++ comments and string literals while preserving line count."""
    out = []
    i = 0
    n = len(text)
    while i < n:
        c = text[i]
        if c == "/" and i + 1 < n and text[i + 1] == "/":
            while i < n and text[i] != "\n":
                i += 1
        elif c == "/" and i + 1 < n and text[i + 1] == "*":
            i += 2
            while i + 1 < n and not (text[i] == "*" and text[i + 1] == "/"):
                if text[i] == "\n":
                    out.append("\n")
                i += 1
            i += 2
        elif c in ('"', "'"):
            q = c
            out.append(q)
            i += 1
            while i < n and text[i] != q:
                if text[i] == "\\" and i + 1 < n:
                    i += 2
                    continue
                if text[i] == "\n":
                    out.append("\n")
                i += 1
            if i < n:
                out.append(q)
                i += 1
        else:
            out.append(c)
            i += 1
    return "".join(out)


def lint_source(path: Path, raw_text: str) -> list[str]:
    """Return list of policy lint violations for a single game TU."""
    errors = []
    code = strip_comments_and_strings(raw_text)

    # 1. Must include ds_compat.h, must NOT include m2c.h
    if re.search(r'#\s*include\s*["<]m2c\.h[">]', raw_text):
        errors.append("banned include: m2c.h (use ds_compat.h)")
    if not re.search(r'#\s*include\s*["<]ds_compat\.h[">]', raw_text):
        errors.append("missing required include: ds_compat.h")

    # 2. Banned raw m2c macros/types
    if re.search(r"\bM2C_FIELD\b", code):
        errors.append("banned macro: M2C_FIELD (use DS_FIELD_R/DS_FIELD_W/DS_FIELD_PTR)")
    if re.search(r"\bM2C_UNK\b", code):
        errors.append("banned type: M2C_UNK (use s32/u32/ds_ptr)")

    # 3. Banned LP64-unsafe `long` keyword (use s32/u32/s64/u64)
    if re.search(r"\blong\b", code):
        errors.append("banned type keyword: long (use exact-width s32/u32/s64/u64)")

    # 4. Banned raw 0x0400xxxx MMIO pointer casts / dereferences
    if re.search(r"\(\s*(?:volatile\s+|const\s+)*[A-Za-z_]\w*\s*\*+\s*\)\s*(?:\(\s*)?0x0?400[0-9a-fA-F]{4}", code):
        errors.append("banned raw MMIO pointer cast to 0x0400xxxx (use DS_MMIO_R*/DS_MMIO_W*)")
    if re.search(r"\bDS_PTR\s*\([^,]+,\s*0x0?400[0-9a-fA-F]{4}", code):
        errors.append("banned DS_PTR on MMIO address 0x0400xxxx (use DS_MMIO_R*/DS_MMIO_W*)")

    # 5. Banned host pointer -> 32-bit int casts on addresses of host variables
    if re.search(r"\(\s*[su]32\s*\)\s*&", code):
        errors.append("banned host pointer-to-32-bit-int cast `(u32/s32)&...` (use DS_ADDR/ds_ptr)")

    # 6. Banned lifted ARM code or inline assembly
    if re.search(r"\b(__asm|__asm__|asm)\b", code):
        errors.append("banned inline assembly (must be 100% pure native C11/C++17)")
    if re.search(r"\b(arm2c|nds_ic)\b", code):
        errors.append("banned arm2c lifted runtime reference")

    # 7. Catch 64-bit host pointer fields inside structs mapped onto DS memory via DS_PTR(...)
    ds_ptr_types = set(re.findall(r"\bDS_PTR\s*\(\s*([A-Za-z_]\w*)\s*,", code))
    if ds_ptr_types:
        for m in re.finditer(r"\btypedef\s+struct\s*(?:[A-Za-z_]\w*)?\s*\{([^}]*)\}\s*([A-Za-z_]\w*)\s*;", code):
            body, name = m.group(1), m.group(2)
            if name in ds_ptr_types and "*" in body:
                errors.append(
                    f"64-bit layout hazard: struct `{name}` used in DS_PTR() contains raw host pointer `*` (use `ds_ptr`)"
                )
        for m in re.finditer(r"\bstruct\s+([A-Za-z_]\w*)\s*\{([^}]*)\}\s*;", code):
            name, body = m.group(1), m.group(2)
            if name in ds_ptr_types and "*" in body:
                errors.append(
                    f"64-bit layout hazard: struct `{name}` used in DS_PTR() contains raw host pointer `*` (use `ds_ptr`)"
                )

    return errors


def compile_unit(path: Path) -> tuple[bool, str]:
    cmd = (CXX_FLAGS if path.suffix == ".cpp" else C_FLAGS) + [str(path)]
    proc = subprocess.run(cmd, capture_output=True, text=True)
    if proc.returncode == 0:
        return True, ""
    out = (proc.stderr or proc.stdout).strip()
    return False, out


def resolve_unit_path(name_or_path: str) -> Path | None:
    p = Path(name_or_path)
    if p.is_file():
        return p.resolve()
    stem = p.stem if p.suffix in (".c", ".cpp") else name_or_path
    for ext in (".c", ".cpp"):
        cand = GAME_DIR / f"{stem}{ext}"
        if cand.is_file():
            return cand
    return None


def check_one(path: Path) -> tuple[bool, list[str]]:
    raw = path.read_text(errors="replace")
    errs = lint_source(path, raw)
    ok_cc, cc_msg = compile_unit(path)
    if not ok_cc:
        errs.append(cc_msg)
    return (len(errs) == 0), errs


def main():
    ap = argparse.ArgumentParser(description="Single-TU compile + policy lint gate for lsw2-native")
    ap.add_argument("units", nargs="*", help="Function names (e.g. func_02001778) or file paths")
    ap.add_argument("--file", dest="files", action="append", default=[], help="Explicit file path to check")
    ap.add_argument("--all", action="store_true", help="Check all files under src/game/")
    ap.add_argument("--fail-list", help="Write failing function stems (one per line) to this file")
    ap.add_argument("--quiet", action="store_true", help="Only print summary and failures")
    args = ap.parse_args()

    targets: list[Path] = []
    if args.all:
        targets = sorted(p for p in GAME_DIR.iterdir() if p.suffix in (".c", ".cpp"))
    else:
        for f in args.files:
            p = resolve_unit_path(f)
            if not p:
                print(f"FAIL {f}: file not found", file=sys.stderr)
                sys.exit(1)
            targets.append(p)
        for u in args.units:
            p = resolve_unit_path(u)
            if not p:
                print(f"FAIL {u}: not found under {GAME_DIR}", file=sys.stderr)
                sys.exit(1)
            targets.append(p)

    if not targets:
        print("No units specified (pass function names or --all).", file=sys.stderr)
        sys.exit(2)

    passed = 0
    failed_names = []

    for path in targets:
        ok, errs = check_one(path)
        if ok:
            passed += 1
            if not args.quiet:
                print(f"PASS {path.stem} ({path.name})")
        else:
            failed_names.append(path.stem)
            print(f"FAIL {path.stem} ({path.name}):")
            for e in errs:
                for line in e.splitlines():
                    print(f"  {line}")

    if args.fail_list:
        Path(args.fail_list).parent.mkdir(parents=True, exist_ok=True)
        Path(args.fail_list).write_text("\n".join(failed_names) + ("\n" if failed_names else ""))

    total = len(targets)
    if total > 1 or args.quiet:
        print(f"Summary: {passed}/{total} passed, {len(failed_names)} failed")

    sys.exit(0 if not failed_names else 1)


if __name__ == "__main__":
    main()
