"""Reviewed native function names, kept separate from immutable DS symbols.

No source rewriting is performed here. Proposed entries have no generated effect.
See NAMING.md for the review contract; the initial registry is deliberately empty.
"""

from __future__ import annotations

import json
import re
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable, Mapping

DEFAULT_REGISTRY = Path(__file__).resolve().parents[1] / "config/function_names.json"
FIELDS = {
    "symbol", "address", "native_name", "subsystem", "basis", "evidence",
    "status", "reviewer",
}
RESERVED = set("""
    alignas alignof and and_eq asm auto bitand bitor bool break case catch char
    char8_t char16_t char32_t class compl concept const consteval constexpr
    constinit const_cast continue co_await co_return co_yield decltype default
    delete do double dynamic_cast else enum explicit export extern false float
    for friend goto if inline int long mutable namespace new noexcept not not_eq
    nullptr operator or or_eq private protected public register reinterpret_cast
    requires restrict return short signed sizeof static static_assert static_cast
    struct switch template this thread_local throw true try typedef typeid
    typename union unsigned using virtual void volatile wchar_t while xor xor_eq
    s8 u8 s16 u16 s32 u32 s64 u64 f32 f64 size_t
""".split())


@dataclass(frozen=True)
class FunctionName:
    symbol: str
    address: int
    native_name: str
    subsystem: str
    basis: str
    evidence: tuple[str, ...]
    status: str
    reviewer: str


class NamingRegistry:
    def __init__(self, entries: Iterable[FunctionName]):
        self.entries = tuple(entries)
        self.approved = {
            entry.symbol: entry
            for entry in self.entries
            if entry.status == "approved"
        }
        self._originals = {
            entry.native_name: entry.symbol for entry in self.approved.values()
        }

    def native_name(self, symbol: str) -> str:
        entry = self.approved.get(symbol)
        return entry.native_name if entry else symbol

    def original_symbol(self, native_name: str) -> str:
        return self._originals.get(native_name, native_name)

    def rename_prototype(self, symbol: str, declaration: str) -> str:
        """Change only the declared identifier, never its NDS ABI or parameters."""
        if symbol not in self.approved:
            return declaration
        # Match the leading declarator, not parameter names or trailing comments.
        pattern = rf"^([A-Za-z_][\w\s*]*?\b){re.escape(symbol)}(?=\s*\()"
        result, count = re.subn(
            pattern,
            lambda match: match.group(1) + self.native_name(symbol),
            declaration,
        )
        if count != 1:
            raise ValueError(f"cannot identify prototype declarator for {symbol}")
        return result


def _unique_keys(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError(f"duplicate JSON key: {key}")
        result[key] = value
    return result


def load_registry(
    path: Path,
    function_symbols: Mapping[str, int],
    reserved_names: Iterable[str] = (),
) -> NamingRegistry:
    """Fail closed on malformed, conflicting or address-inconsistent entries."""
    document = json.loads(path.read_text(), object_pairs_hook=_unique_keys)
    if not isinstance(document, dict) or set(document) != {
        "schema_version", "functions"
    }:
        raise ValueError("registry requires only schema_version and functions")
    if type(document["schema_version"]) is not int or document["schema_version"] != 1:
        raise ValueError("unsupported function-name schema_version (expected 1)")
    if not isinstance(document["functions"], list):
        raise ValueError("registry functions must be an array")

    reserved = set(function_symbols) | set(reserved_names) | RESERVED
    seen_symbols: set[str] = set()
    seen_addresses: set[int] = set()
    seen_names: set[str] = set()
    entries = []
    for index, row in enumerate(document["functions"]):
        label = f"registry functions[{index}]"
        if not isinstance(row, dict) or set(row) != FIELDS:
            raise ValueError(f"{label}: expected fields {sorted(FIELDS)}")
        for key in FIELDS - {"evidence"}:
            if not isinstance(row[key], str) or row[key] != row[key].strip():
                raise ValueError(f"{label}: {key} must be a trimmed string")

        symbol, address = row["symbol"], row["address"]
        if not re.fullmatch(r"func_[0-9a-f]{8}", symbol):
            raise ValueError(f"{label}: only anonymous func_XXXXXXXX symbols supported")
        if not re.fullmatch(r"0x[0-9a-f]{8}", address):
            raise ValueError(f"{label}: address must be lowercase 0xXXXXXXXX")
        va = int(address, 16)
        if va != int(symbol[5:], 16) or function_symbols.get(symbol) != va:
            raise ValueError(f"{label}: {symbol} address disagrees with reference")
        if not (0x01FF8000 <= va < 0x02000000 or 0x02000000 <= va < 0x02400000):
            raise ValueError(f"{label}: address outside ITCM/ARM9 RAM")

        name, subsystem = row["native_name"], row["subsystem"]
        if (
            not re.fullmatch(r"[A-Za-z][A-Za-z0-9_]*", name)
            or "__" in name
            or name.startswith(("ds_", "DS_", "LSW2_", "func_", "data_"))
            or name in reserved
        ):
            raise ValueError(f"{label}: invalid, reserved or colliding native_name")
        if not re.fullmatch(r"[a-z][a-z0-9]*(?:_[a-z0-9]+)*", subsystem):
            raise ValueError(f"{label}: subsystem must be lower_snake_case")
        if row["basis"] not in {"recovered", "descriptive"}:
            raise ValueError(f"{label}: basis must be recovered or descriptive")
        if row["basis"] == "descriptive":
            prefix = f"game_{subsystem}_"
            if not re.fullmatch(r"[a-z][a-z0-9]*(?:_[a-z0-9]+)*", name):
                raise ValueError(f"{label}: descriptive names must be lower_snake_case")
            if not name.startswith(prefix) or len(name) <= len(prefix):
                raise ValueError(f"{label}: descriptive name must start with {prefix}")
        evidence = row["evidence"]
        if not isinstance(evidence, list) or not evidence or not all(
            isinstance(item, str) and item.strip() == item and item
            for item in evidence
        ):
            raise ValueError(f"{label}: evidence must contain nonempty references")
        if row["status"] not in {"proposed", "approved"}:
            raise ValueError(f"{label}: status must be proposed or approved")
        if row["status"] == "approved" and not row["reviewer"]:
            raise ValueError(f"{label}: approved entries require a reviewer")
        if symbol in seen_symbols or va in seen_addresses or name in seen_names:
            raise ValueError(f"{label}: duplicate symbol, address or native_name")
        seen_symbols.add(symbol)
        seen_addresses.add(va)
        seen_names.add(name)
        entries.append(FunctionName(
            symbol, va, name, subsystem, row["basis"], tuple(evidence),
            row["status"], row["reviewer"],
        ))
    return NamingRegistry(entries)


def write_or_check_outputs(outputs: Mapping[Path, str], check: bool) -> bool:
    """In check mode compare exact bytes, without creating or updating files."""
    if check:
        different = [
            path for path, text in outputs.items()
            if not path.is_file() or path.read_bytes() != text.encode("utf-8")
        ]
        for path in different:
            print(f"generated output differs: {path}")
        return not different
    for path, text in outputs.items():
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")
    return True
