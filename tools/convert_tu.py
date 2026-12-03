#!/usr/bin/env python3
"""Deterministic pre-converter from ../lsw2-cpp (or job scratch) into src/game/<name>.c.

Converts 32-bit ARM9 mwccarm C/C++ idioms into 64-bit-safe C11 using the
immutable lsw2-native `include/ds_compat.h` + `include/game_protos.h` contract.

Usage:
  python3 tools/convert_tu.py func_02001778 func_02001990
  python3 tools/convert_tu.py --from-list work/list.txt
  python3 tools/convert_tu.py --all [--overwrite]
  python3 tools/convert_tu.py --source /path/to/file.c --name func_02001778

Never modifies ../lsw2-cpp, ../lsw2port, or ../lsw2-repair-checkpoint.
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

NATIVE_ROOT = Path(__file__).resolve().parent.parent
WS_ROOT = NATIVE_ROOT.parent
CPP_ROOT = WS_ROOT / "lsw2-cpp"
MANIFEST_PATH = NATIVE_ROOT / "config" / "source_manifest.json"
INCLUDE_DIR = NATIVE_ROOT / "include"
GAME_DIR = NATIVE_ROOT / "src" / "game"

LIBC_COLLISIONS = {
    "main", "Entry", "abort", "exit", "fabs", "frexp", "ldexp", "modf",
    "memcpy", "memset", "memmove", "memcmp", "memchr",
    "strcpy", "strncpy", "strcat", "strncat", "strchr", "strrchr", "strstr",
    "strcmp", "strncmp", "strlen", "strspn", "strcspn", "strpbrk", "strtok",
    "sprintf", "snprintf", "vsprintf", "vsnprintf", "printf", "vprintf", "sscanf",
    "fprintf", "vfprintf", "fflush", "fopen", "fclose", "fread", "fwrite",
    "fseek", "ftell", "fgets", "fputs", "fgetc", "fputc", "puts", "putchar", "getchar",
    "wcstombs", "wctomb", "mbstowcs", "mbtowc", "mblen",
    "malloc", "calloc", "realloc", "free", "qsort", "bsearch", "abs", "labs",
    "div", "ldiv", "rand", "srand", "atoi", "atol", "strtol", "strtoul",
    "sin", "cos", "tan", "sqrt", "pow", "floor", "ceil", "fmod", "log", "exp",
    "atan", "atan2", "asin", "acos", "signal", "raise", "clock", "time",
}


def load_known_symbols() -> set[str]:
    syms = set()
    p = INCLUDE_DIR / "ds_symbols.h"
    if p.is_file():
        for m in re.finditer(r"^#define\s+ds_sym_addr_([A-Za-z_]\w*)\s+", p.read_text(), re.M):
            syms.add(m.group(1))
    return syms


def load_game_protos() -> dict[str, tuple[str, list[str]]]:
    """Return dict[c_name -> (ret_type, [param_types])] from include/game_protos.h."""
    protos = {}
    p = INCLUDE_DIR / "game_protos.h"
    if not p.is_file():
        return protos
    for line in p.read_text().splitlines():
        m = re.match(r"^([A-Za-z_]\w*)\s+([A-Za-z_]\w*)\s*\(([^)]*)\)\s*;", line.strip())
        if not m:
            continue
        ret, name, params_str = m.group(1), m.group(2), m.group(3).strip()
        params = [] if (not params_str or params_str == "void") else [x.strip() for x in params_str.split(",")]
        protos[name] = (ret, params)
    return protos


def find_matching_paren(s: str, open_idx: int) -> int:
    depth = 0
    in_str = None
    i = open_idx
    n = len(s)
    while i < n:
        c = s[i]
        if in_str:
            if c == "\\" and i + 1 < n:
                i += 2
                continue
            if c == in_str:
                in_str = None
        else:
            if c in ('"', "'"):
                in_str = c
            elif c == "(":
                depth += 1
            elif c == ")":
                depth -= 1
                if depth == 0:
                    return i
        i += 1
    return -1


def split_top_level_args(arg_str: str) -> list[str]:
    args = []
    cur = []
    depth = 0
    in_str = None
    i = 0
    n = len(arg_str)
    while i < n:
        c = arg_str[i]
        if in_str:
            cur.append(c)
            if c == "\\" and i + 1 < n:
                cur.append(arg_str[i + 1])
                i += 2
                continue
            if c == in_str:
                in_str = None
        else:
            if c in ('"', "'"):
                in_str = c
                cur.append(c)
            elif c in "([{":
                depth += 1
                cur.append(c)
            elif c in ")]}":
                depth -= 1
                cur.append(c)
            elif c == "," and depth == 0:
                args.append("".join(cur).strip())
                cur = []
            else:
                cur.append(c)
        i += 1
    tail = "".join(cur).strip()
    if tail:
        args.append(tail)
    return args


def normalize_field_type(raw_type: str) -> str:
    """Convert M2C_FIELD 2nd arg (e.g. `u32 *`, `void **`, `Obj **`, `s8 *`) to value type T."""
    t = raw_type.strip()
    # Strip one trailing `*` (M2C_FIELD takes pointer-to-field-type)
    if t.endswith("*"):
        inner = t[:-1].strip()
    else:
        inner = t
    # If inner is still a pointer or function pointer -> ds_ptr
    if "*" in inner or "(" in inner:
        return "ds_ptr"
    inner = re.sub(r"\b(const|volatile)\b", "", inner).strip()
    scalar_map = {
        "M2C_UNK": "s32",
        "int": "s32",
        "signed int": "s32",
        "long": "s32",
        "signed long": "s32",
        "unsigned": "u32",
        "unsigned int": "u32",
        "unsigned long": "u32",
        "short": "s16",
        "unsigned short": "u16",
        "signed char": "s8",
        "char": "s8",
        "unsigned char": "u8",
        "long long": "s64",
        "unsigned long long": "u64",
    }
    return scalar_map.get(inner, inner)


def mmio_width_for_type(t: str) -> str | None:
    t = re.sub(r"\b(const|volatile)\b", "", t).strip()
    if t in ("u8", "s8", "vu8", "vs8", "char", "signed char", "unsigned char"):
        return "8"
    if t in ("u16", "s16", "vu16", "vs16", "short", "unsigned short"):
        return "16"
    if t in ("u32", "s32", "vu32", "vs32", "int", "unsigned int", "long", "unsigned long", "M2C_UNK", "ds_ptr"):
        return "32"
    if t in ("u64", "s64", "vu64", "vs64", "long long", "unsigned long long"):
        return "64"
    return None


def parse_cpp_classes(text: str) -> tuple[str, dict[str, dict[str, tuple[int, str, list[str]]]]]:
    """Parse decl-only C++ classes with virtual methods.

    Returns (text_with_classes_lowered, class_vtables) where
    class_vtables[ClassName][method_name] = (slot_byte_offset, ret_type, [arg_types]).
    """
    vtables: dict[str, dict[str, tuple[int, str, list[str]]]] = {}

    def repl_class(m):
        cname = m.group(1)
        body = m.group(2)
        slots = {}
        data_fields = []
        slot_idx = 0
        has_virtual = False

        for raw_line in body.splitlines():
            line = re.sub(r"//.*", "", raw_line).strip()
            if not line or line in ("public:", "private:", "protected:"):
                continue
            vm = re.match(r"virtual\s+([A-Za-z_][\w\s\*]*?)\b([A-Za-z_]\w*)\s*\(([^)]*)\)\s*(?:=\s*0)?\s*;", line)
            if vm:
                has_virtual = True
                ret_raw = vm.group(1).strip()
                mname = vm.group(2)
                params_raw = vm.group(3).strip()
                ret_t = "ds_ptr" if "*" in ret_raw else (ret_raw if ret_raw in ("void", "s8", "u8", "s16", "u16", "s32", "u32", "s64", "u64") else "s32")
                ptypes = []
                if params_raw and params_raw != "void":
                    for p in split_top_level_args(params_raw):
                        if "*" in p:
                            ptypes.append("ds_ptr")
                        else:
                            toks = [x for x in re.findall(r"[A-Za-z_]\w*", p) if x not in ("const", "volatile")]
                            base = toks[0] if toks else "s32"
                            ptypes.append(base if base in ("s8", "u8", "s16", "u16", "s32", "u32", "s64", "u64", "ds_ptr", "ds_vec3") else "s32")
                slots[mname] = (slot_idx * 4, ret_t, ptypes)
                slot_idx += 1
            else:
                # Non-virtual data member
                if line.endswith(";"):
                    # Convert pointer fields to ds_ptr
                    if "*" in line:
                        fm = re.search(r"\*\s*([A-Za-z_]\w*(?:\s*\[[^\]]+\])?)\s*;", line)
                        if fm:
                            data_fields.append(f"    ds_ptr {fm.group(1)};")
                        else:
                            data_fields.append(f"    {line}")
                    else:
                        data_fields.append(f"    {line}")

        if has_virtual:
            vtables[cname] = slots
            if data_fields:
                # Preserve data layout with explicit 4-byte ds_ptr vtable at +0
                struct_lines = [f"typedef struct {cname} {{", "    ds_ptr vtable;"] + data_fields + [f"}} {cname};"]
                return "\n".join(struct_lines)
            return f"/* Lowered decl-only C++ vtable class {cname} to DS_VCALL */"
        return m.group(0)

    out = re.sub(r"\bclass\s+([A-Za-z_]\w*)\s*\{([^}]*)\}\s*;", repl_class, text, flags=re.S)
    return out, vtables


def lower_m2c_fields(text: str) -> str:
    """Iteratively replace M2C_FIELD(base, type, off) with DS_FIELD_* / DS_MMIO_* / DS_VCALL."""
    # First handle nested virtual-call idiom:
    # M2C_FIELD(M2C_FIELD(base - (s8 *) 0, void **, 0), ret(**)(...), off)(args)
    # Simplify `x - (s8 *) 0` -> `x`
    text = re.sub(r"\b([A-Za-z_]\w*)\s*-\s*\(\s*[su]8\s*\*\s*\)\s*0\b", r"\1", text)

    safety = 0
    while "M2C_FIELD(" in text and safety < 2000:
        safety += 1
        idx = text.find("M2C_FIELD(")
        open_p = idx + len("M2C_FIELD")
        close_p = find_matching_paren(text, open_p)
        if close_p == -1:
            break
        inner = text[open_p + 1 : close_p]
        # If inner contains a nested M2C_FIELD, replace the innermost one first
        nested_rel = inner.find("M2C_FIELD(")
        if nested_rel != -1:
            # Check for vtable call pattern: M2C_FIELD(M2C_FIELD(obj, void **, 0), RET(**)(ARGS), SLOT)(CALL_ARGS)
            args_outer = split_top_level_args(inner)
            if len(args_outer) == 3 and "(**)" in args_outer[1]:
                nested_call = args_outer[0].strip()
                if nested_call.startswith("M2C_FIELD(") and nested_call.endswith(")"):
                    n_args = split_top_level_args(nested_call[len("M2C_FIELD(") : -1])
                    if len(n_args) == 3 and n_args[2].strip() in ("0", "0x0", "0u"):
                        obj_expr = n_args[0].strip()
                        slot_expr = args_outer[2].strip()
                        # Check for immediate call `(call_args)` after close_p
                        after = text[close_p + 1 :]
                        if after.startswith("("):
                            call_end = find_matching_paren(text, close_p + 1)
                            if call_end != -1:
                                call_args = text[close_p + 2 : call_end].strip()
                                fntype = args_outer[1].replace("(**)", "(*)")
                                fntype = re.sub(r"\bM2C_UNK\b", "s32", fntype)
                                fntype = re.sub(r"\b(?:const\s+|volatile\s+)*[A-Za-z_]\w*\s*\*+", "ds_ptr", fntype)
                                repl = f"DS_VCALL({obj_expr}, {slot_expr}, {fntype}, {call_args})"
                                text = text[:idx] + repl + text[call_end + 1 :]
                                continue
            # Otherwise advance to innermost M2C_FIELD
            idx = open_p + 1 + nested_rel
            open_p = idx + len("M2C_FIELD")
            close_p = find_matching_paren(text, open_p)
            if close_p == -1:
                break
            inner = text[open_p + 1 : close_p]

        args = split_top_level_args(inner)
        if len(args) != 3:
            break
        base, raw_t, off = args[0].strip(), args[1].strip(), args[2].strip()
        val_t = normalize_field_type(raw_t)

        # Check if base is an MMIO literal like `(void *) 0x04000440`
        mmio_m = re.match(r"^(?:\(\s*(?:volatile\s+)?[A-Za-z_]\w*\s*\*\s*\)\s*)?(0x0?400[0-9a-fA-F]{4})u?$", base)
        if mmio_m:
            base_addr = mmio_m.group(1)
            width = mmio_width_for_type(val_t) or "32"
            addr_expr = base_addr if off in ("0", "0x0", "0u") else f"{base_addr}u + {off}"
            # Check for plain assignment `= rhs;`
            after = text[close_p + 1 :]
            assign_m = re.match(r"^[ \t]*=([^=][^;]*);", after)
            if assign_m:
                rhs = assign_m.group(1).strip()
                repl = f"DS_MMIO_W{width}({addr_expr}, {rhs});"
                text = text[:idx] + repl + after[assign_m.end() :]
                continue
            repl = f"DS_MMIO_R{width}({addr_expr})"
            text = text[:idx] + repl + text[close_p + 1 :]
            continue

        # Normal DS arena field access: check for simple assignment `= rhs;` (not ==, !=, <=, >=)
        after = text[close_p + 1 :]
        assign_m = re.match(r"^[ \t]*=([^=][^;]*);", after)
        # Make sure the `=` isn't part of a condition or compound expr with stray parens
        if assign_m and assign_m.group(1).count("(") == assign_m.group(1).count(")"):
            # Only use DS_FIELD_W at statement level (preceded by newline/;/}/else)
            before_line = text[:idx].rsplit("\n", 1)[-1].strip()
            if before_line == "":
                rhs = assign_m.group(1).strip()
                repl = f"DS_FIELD_W({val_t}, {base}, {off}, {rhs});"
                text = text[:idx] + repl + after[assign_m.end() :]
                continue

        repl = f"DS_FIELD_R({val_t}, {base}, {off})"
        text = text[:idx] + repl + text[close_p + 1 :]

    return text


def lower_direct_mmio(text: str) -> str:
    """Replace direct `*(volatile u16/u32/u64 *)0x0400xxxx` reads/writes with DS_MMIO_*."""
    ptr_cast = r"\(\s*\*\s*\(\s*(?:volatile\s+)?(v?[us](?:8|16|32|64)|unsigned\s+short|unsigned\s+int|unsigned\s+long)\s*\*\s*\)\s*(0x0?400[0-9a-fA-F]{4})u?\s*\)"
    ptr_cast_bare = r"\*\s*\(\s*(?:volatile\s+)?(v?[us](?:8|16|32|64)|unsigned\s+short|unsigned\s+int|unsigned\s+long)\s*\*\s*\)\s*(0x0?400[0-9a-fA-F]{4})u?"

    # Compound RMW: `*(u16 *) 0x04000304 |= 0x8000;` or `&= ~...`
    def repl_rmw(m):
        w = mmio_width_for_type(m.group(1)) or "32"
        addr, op, rhs = m.group(2), m.group(3), m.group(4).strip()
        return f"DS_MMIO_W{w}({addr}u, DS_MMIO_R{w}({addr}u) {op} ({rhs}));"

    for pat in (ptr_cast, ptr_cast_bare):
        text = re.sub(rf"{pat}\s*(\||&|\^)=\s*([^;]+);", repl_rmw, text)

    # Plain write: `(*(vu16 *) 0x04000280) = 2;`
    def repl_write(m):
        w = mmio_width_for_type(m.group(1)) or "32"
        addr, rhs = m.group(2), m.group(3).strip()
        return f"DS_MMIO_W{w}({addr}u, {rhs});"

    for pat in (ptr_cast, ptr_cast_bare):
        text = re.sub(rf"{pat}\s*=\s*([^=;][^;]*);", repl_write, text)

    # Reads: `(*(vu32 *) 0x040002B4)` or `*(volatile u16 *) 0x04000006`
    def repl_read(m):
        w = mmio_width_for_type(m.group(1)) or "32"
        addr = m.group(2)
        return f"DS_MMIO_R{w}({addr}u)"

    for pat in (ptr_cast, ptr_cast_bare):
        text = re.sub(pat, repl_read, text)

    return text


def lower_struct_pointer_fields(text: str) -> str:
    """Convert raw pointer fields inside `struct` / `typedef struct` to `ds_ptr`,
    and turn C++ `struct Foo { ... };` into C11 `typedef struct Foo { ... } Foo;`."""
    def convert_body(body: str) -> str:
        new_lines = []
        for line in body.splitlines():
            code_part, sep, comment = line.partition("/*")
            if not sep:
                code_part, sep, comment = line.partition("//")
            if "*" in code_part and ";" in code_part:
                fm = re.match(r"^(\s*)(?:const\s+|volatile\s+)?(?:struct\s+)?[A-Za-z_]\w*\s*\*+\s*([A-Za-z_]\w*(?:\s*\[[^\]]+\])?)\s*;\s*$", code_part)
                if fm:
                    indent, fname = fm.group(1), fm.group(2)
                    tail = f" {sep}{comment}" if sep else ""
                    new_lines.append(f"{indent}ds_ptr {fname};{tail}")
                    continue
            new_lines.append(line)
        return "\n".join(new_lines)

    def repl_typedef_struct(m):
        return m.group(1) + convert_body(m.group(2)) + m.group(3)

    def repl_plain_struct(m):
        name = m.group(1)
        body = convert_body(m.group(2))
        return f"typedef struct {name} {{{body}}} {name};"

    text = re.sub(r"(\btypedef\s+struct\s*(?:[A-Za-z_]\w*)?\s*\{)([^}]*)(\}\s*[A-Za-z_]\w*\s*;)", repl_typedef_struct, text, flags=re.S)
    text = re.sub(r"(?<!typedef\s)\bstruct\s+([A-Za-z_]\w*)\s*\{([^}]*)\}\s*;", repl_plain_struct, text, flags=re.S)
    return text


def convert_source(raw_text: str, fn_name: str, known_syms: set[str], protos: dict) -> str:
    text = raw_text

    # 1. Strip mwccarm metadata comments, m2c.h / engine.h includes, and manual primitive typedefs
    text = re.sub(r"/\*\s*compiler:[^*]*\*/\s*\n?", "", text)
    text = re.sub(r'#\s*include\s*["<](?:m2c|engine)\.h[">]\s*\n?', "", text)
    text = re.sub(r"^[ \t]*typedef\s+(?:signed\s+|unsigned\s+)?(?:char|short|long(?:\s+long)?|int)\s+[su](?:8|16|32|64)\s*;\s*\n?", "", text, flags=re.M)
    text = re.sub(r"^[ \t]*typedef\s+volatile\s+[su](?:8|16|32|64)\s+v[su](?:8|16|32|64)\s*;\s*\n?", "", text, flags=re.M)

    # 2. Parse & lower decl-only C++ vtable classes
    text, vtables = parse_cpp_classes(text)

    # 3. Record & strip local `extern` global data declarations (symbols in ds_symbols.h)
    global_decls: dict[str, tuple[str, bool, bool]] = {}  # sym -> (type, is_ptr, is_array)

    def strip_extern_var(m):
        raw_t = m.group(1).strip()
        sym = m.group(2).strip()
        arr = m.group(3) or ""
        if sym in known_syms:
            is_ptr = "*" in raw_t
            is_arr = bool(arr)
            if is_ptr:
                norm_t = "ds_ptr"
            else:
                norm_t = normalize_field_type(raw_t + "*")
            global_decls[sym] = (norm_t, is_ptr, is_arr)
            return ""
        return m.group(0)

    text = re.sub(
        r'^[ \t]*extern\s+(?:"C"\s+)?([A-Za-z_][\w\s\*]*?)\b([A-Za-z_]\w*)(\s*\[[^\]]*\])?\s*;\s*(?:/\*[^\n]*\*/|//[^\n]*)?\n?',
        strip_extern_var,
        text,
        flags=re.M,
    )

    # 4. Strip local `extern "C" { ... }` blocks and standalone prototypes already in game_protos.h
    def strip_proto_line(line: str, in_extern_c: bool = False) -> bool:
        # Top-level prototypes are never indented (unless inside extern "C" { ... })
        if not in_extern_c and line[:1] in (" ", "\t"):
            return False
        s = re.sub(r"/\*.*?\*/|//.*", "", line).strip()
        if not s or re.match(r"^(?:return|goto|else|do|case|break|continue|if|while|for|switch)\b", s):
            return False
        m = re.match(r"^(?:extern\s+(?:\"C\"\s+)?)?([A-Za-z_][\w\s\*]*?)\b([A-Za-z_]\w*)\s*\([^)]*\)\s*;$", s)
        if m:
            ret_prefix = m.group(1).strip()
            cname = m.group(2)
            if not ret_prefix or ret_prefix in ("return", "goto", "else"):
                return False
            mapped = f"ds_{cname}" if cname in LIBC_COLLISIONS else cname
            if mapped in protos or cname in protos:
                return True
        return False

    # Unwrap `extern "C" { ... }` blocks first
    def unwrap_extern_c_block(m):
        inner = m.group(1)
        kept = [ln for ln in inner.splitlines() if not strip_proto_line(ln, in_extern_c=True)]
        kept_nonempty = [ln for ln in kept if ln.strip()]
        return "\n".join(kept_nonempty) + ("\n" if kept_nonempty else "")

    text = re.sub(r'extern\s+"C"\s*\{([^}]*)\}', unwrap_extern_c_block, text, flags=re.S)
    text = "\n".join(ln for ln in text.splitlines() if not strip_proto_line(ln, in_extern_c=False)) + "\n"
    text = re.sub(r'\bextern\s+"C"\s+', "", text)

    # 5. Lower virtual calls `expr->method(args)` using parsed class vtables
    if vtables:
        # Track variable/field -> ClassName mappings (both params, fields, and local decls)
        var_to_class: dict[str, str] = {}
        for cname in vtables:
            for vm in re.finditer(rf"\b{re.escape(cname)}\s*\*\s*([A-Za-z_]\w*)", text):
                var_to_class[vm.group(1)] = cname

        for var, cname in var_to_class.items():
            slots = vtables[cname]
            for mname, (slot_off, ret_t, ptypes) in slots.items():
                pat = re.compile(rf"((?:[A-Za-z_]\w*(?:->|\.))*\b{re.escape(var)}(?:\[[^\]]+\])?)\s*->\s*{re.escape(mname)}\s*\(")
                while True:
                    m = pat.search(text)
                    if not m:
                        break
                    recv = m.group(1)
                    open_p = m.end() - 1
                    close_p = find_matching_paren(text, open_p)
                    if close_p == -1:
                        break
                    raw_args = text[open_p + 1 : close_p].strip()
                    sig_args = ["ds_ptr"] + ptypes
                    fntype = f"{ret_t} (*)({', '.join(sig_args)})"
                    call_args = f"{recv}, {raw_args}" if raw_args else recv
                    repl = f"DS_VCALL({recv}, 0x{slot_off:02x}u, {fntype}, {call_args})"
                    text = text[: m.start()] + repl + text[close_p + 1 :]

        # Rewrite remaining `ClassName *var = (ClassName *) expr;` -> `ds_ptr var = (ds_ptr)(expr);`
        for cname in vtables:
            text = re.sub(rf"\b{re.escape(cname)}\s*\*\s*([A-Za-z_]\w*)\s*=\s*\(\s*{re.escape(cname)}\s*\*\s*\)\s*", r"ds_ptr \1 = (ds_ptr)", text)
            text = re.sub(rf"\(\s*{re.escape(cname)}\s*\*\s*\)", "(ds_ptr)", text)
            text = re.sub(rf"\b{re.escape(cname)}\s*\*", "ds_ptr ", text)

    # 6. Lower struct pointer fields to ds_ptr
    text = lower_struct_pointer_fields(text)

    # 7. Replace `&sym` for known DS symbols with `DS_ADDR(sym)`
    for sym in sorted(global_decls.keys(), key=len, reverse=True):
        text = re.sub(rf"\(\s*[su](?:8|16|32)\s*\*\s*\)\s*&\s*{re.escape(sym)}\b", f"DS_ADDR({sym})", text)
        text = re.sub(rf"\(\s*[su]32\s*\)\s*&\s*{re.escape(sym)}\b", f"DS_ADDR({sym})", text)
        text = re.sub(rf"&\s*{re.escape(sym)}\b", f"DS_ADDR({sym})", text)

    # 8. Lower M2C_FIELD(...) and direct MMIO dereferences
    text = lower_m2c_fields(text)
    text = lower_direct_mmio(text)

    # 9. Replace bare references to known DS global symbols with DS_GLOBAL / DS_ADDR
    for sym, (gtype, is_ptr, is_arr) in sorted(global_decls.items(), key=lambda kv: len(kv[0]), reverse=True):
        # Skip occurrences already inside DS_ADDR(sym) or DS_GLOBAL(..., sym)
        if is_arr:
            text = re.sub(rf"(?<!DS_ADDR\()(?<!_)\b{re.escape(sym)}\b", f"DS_ADDR({sym})", text)
        else:
            text = re.sub(rf"(?<!DS_ADDR\()(?<!, )\b{re.escape(sym)}\b", f"DS_GLOBAL({gtype}, {sym})", text)

    # 10. Replace remaining M2C_UNK and cast idioms
    text = re.sub(r"\bM2C_UNK\b", "s32", text)
    text = re.sub(r"\(\s*(?:void|s8|u8|s16|u16|s32|u32)\s*\*\s*\)\s*NULL\b", "0u", text)

    # 11. Normalize main function definition signature to match include/game_protos.h
    c_fn_name = f"ds_{fn_name}" if fn_name in LIBC_COLLISIONS else fn_name
    ds_ptr_params: set[str] = set()
    if c_fn_name in protos:
        canon_ret, canon_params = protos[c_fn_name]
        sig_pat = re.compile(
            rf"(^|\n)([ \t]*)([A-Za-z_][\w\s\*]*?)\b{re.escape(fn_name)}\s*\(([^)]*)\)\s*\{{",
            re.M,
        )
        m = sig_pat.search(text)
        if m:
            body_after = text[m.end() :]
            raw_params = m.group(4).strip()
            bind_lines = []
            if not raw_params or raw_params == "void":
                new_params_str = "void"
            else:
                orig_plist = split_top_level_args(raw_params)
                rebuilt = []
                for idx_p, orig_p in enumerate(orig_plist):
                    if orig_p.strip() == "...":
                        rebuilt.append("...")
                        continue
                    ptype = canon_params[idx_p] if idx_p < len(canon_params) else "s32"
                    toks = re.findall(r"[A-Za-z_]\w*", orig_p)
                    pname = toks[-1] if len(toks) >= 2 else f"arg{idx_p}"
                    # Check if originally a typed non-void pointer that is dereferenced via `->`, `[`, or `*pname`
                    is_orig_ptr = "*" in orig_p
                    orig_base = re.sub(r"\b(const|volatile)\b", "", orig_p.split("*")[0]).strip() if is_orig_ptr else ""
                    uses_deref = (
                        is_orig_ptr
                        and orig_base != "void"
                        and bool(re.search(rf"\b{re.escape(pname)}\s*(?:->|\[)|\*\s*{re.escape(pname)}\b", body_after))
                        and not bool(re.search(rf"\bDS_(?:FIELD_[RWP]|VCALL)\s*\([^;]*\b{re.escape(pname)}\b", body_after))
                    )
                    if ptype == "ds_ptr" and uses_deref:
                        va_name = f"{pname}_va"
                        rebuilt.append(f"ds_ptr {va_name}")
                        bind_lines.append(f"    {orig_base} *{pname} = ({va_name} != 0u) ? DS_PTR({orig_base}, {va_name}) : NULL;")
                    else:
                        rebuilt.append(f"{ptype} {pname}")
                        if ptype == "ds_ptr":
                            ds_ptr_params.add(pname)
                new_params_str = ", ".join(rebuilt)
            bind_block = ("\n" + "\n".join(bind_lines)) if bind_lines else ""
            new_sig = f"{m.group(1)}{m.group(2)}{canon_ret} {c_fn_name}({new_params_str}) {{{bind_block}"
            text = text[: m.start()] + new_sig + text[m.end() :]

    # 11b. Convert local `s8 *var;` / `u8 *var;` / `void *var;` used only as DS addresses to `ds_ptr var;`
    for lm in reversed(list(re.finditer(r"^([ \t]*)(?:s8|u8|void)\s*\*\s*([A-Za-z_]\w*)\s*;", text, re.M))):
        vname = lm.group(2)
        after_decl = text[lm.end() :]
        rhs_pat = (
            rf"\b{re.escape(vname)}\s*=\s*(?:DS_ADDR\(|(?:{'|'.join(re.escape(p) for p in ds_ptr_params)})\b)"
            if ds_ptr_params
            else rf"\b{re.escape(vname)}\s*=\s*DS_ADDR\("
        )
        if re.search(rhs_pat, after_decl):
            if not re.search(rf"\b{re.escape(vname)}\s*(?:->|\[)|\*\s*{re.escape(vname)}\b", after_decl):
                text = text[: lm.start()] + f"{lm.group(1)}ds_ptr {vname};" + text[lm.end() :]
                ds_ptr_params.add(vname)

    # Simplify `(s8 *) ds_ptr_var + off` -> `ds_ptr_var + off`
    for vp in ds_ptr_params:
        text = re.sub(rf"\(\s*(?:s8|u8|void)\s*\*\s*\)\s*{re.escape(vp)}\b", vp, text)

    # 12. Rename calls to libc-colliding DS functions (`memcpy(` -> `ds_memcpy(`)
    for cname in LIBC_COLLISIONS:
        if cname in ("main", "Entry"):
            continue
        text = re.sub(rf"(?<!ds_)\b{re.escape(cname)}\s*\(", f"ds_{cname}(", text)

    # Collapse excessive blank lines
    text = re.sub(r"\n{3,}", "\n\n", text).strip()

    header = (
        f"/* Converted from lsw2-cpp ({fn_name}) for lsw2-native (32-bit NDS Virtual Arena). */\n"
        '#include "ds_compat.h"\n'
        '#include "game_protos.h"\n\n'
    )
    return header + text + "\n"


def read_manifest_source(entry: dict) -> str | None:
    tier = entry["source_tier"]
    ref = entry["source_ref"]
    if not ref:
        return None
    if tier in ("head", "job"):
        p = Path(ref)
        return p.read_text(errors="replace") if p.is_file() else None
    if tier == "branch":
        br, rel = ref.split(":", 1)
        try:
            return subprocess.check_output(
                ["git", "-C", str(CPP_ROOT), "show", f"{br}:{rel}"],
                stderr=subprocess.DEVNULL,
            ).decode(errors="replace")
        except subprocess.CalledProcessError:
            return None
    return None


def main():
    ap = argparse.ArgumentParser(description="Deterministic pre-converter into src/game/<name>.c")
    ap.add_argument("functions", nargs="*", help="Function names from config/source_manifest.json")
    ap.add_argument("--from-list", help="Text file of function names (one per line)")
    ap.add_argument("--all", action="store_true", help="Convert all non-missing functions in manifest")
    ap.add_argument("--source", help="Explicit source file path (requires --name)")
    ap.add_argument("--name", help="Target function name when using --source")
    ap.add_argument("--overwrite", action="store_true", help="Overwrite existing src/game/<name>.c")
    ap.add_argument("--stdout", action="store_true", help="Print converted C to stdout instead of writing")
    args = ap.parse_args()

    known_syms = load_known_symbols()
    protos = load_game_protos()
    GAME_DIR.mkdir(parents=True, exist_ok=True)

    if args.source:
        if not args.name:
            print("Error: --source requires --name", file=sys.stderr)
            sys.exit(2)
        raw = Path(args.source).read_text(errors="replace")
        out_c = convert_source(raw, args.name, known_syms, protos)
        if args.stdout:
            sys.stdout.write(out_c)
        else:
            dst = GAME_DIR / f"{args.name}.c"
            dst.write_text(out_c)
            print(f"Wrote {dst}")
        return

    manifest = json.loads(MANIFEST_PATH.read_text())
    by_name = {f["name"]: f for f in manifest["functions"]}

    wanted = list(args.functions)
    if args.from_list:
        for line in Path(args.from_list).read_text().splitlines():
            s = line.strip()
            if s and not s.startswith("#"):
                wanted.append(s)
    if args.all:
        wanted = [f["name"] for f in manifest["functions"] if f["source_tier"] != "missing"]

    if not wanted:
        print("No functions specified (pass names, --from-list, --all, or --source).", file=sys.stderr)
        sys.exit(2)

    converted = 0
    skipped = 0
    missing = 0

    for name in wanted:
        entry = by_name.get(name)
        if not entry:
            print(f"WARN: {name} not in source_manifest.json", file=sys.stderr)
            missing += 1
            continue
        dst = GAME_DIR / f"{name}.c"
        if dst.exists() and not args.overwrite and not args.stdout:
            skipped += 1
            continue
        raw = read_manifest_source(entry)
        if raw is None:
            missing += 1
            continue
        out_c = convert_source(raw, name, known_syms, protos)
        if args.stdout:
            sys.stdout.write(out_c)
        else:
            dst.write_text(out_c)
            converted += 1

    if not args.stdout:
        print(f"Converted: {converted}, Skipped (existing): {skipped}, Missing source: {missing}")


if __name__ == "__main__":
    main()
