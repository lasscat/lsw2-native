#!/usr/bin/env python3
"""Read-only inventory harvester for lsw2-native.

Scans ../lsw2-cpp (report.json, symbols.txt, src/auto/, remote/local branches)
and ../lsw2-repair-checkpoint/worker-records/jobs/ to build:
  - config/source_manifest.json
  - config/missing_and_audit.md

Never modifies ../lsw2-cpp or ../lsw2-repair-checkpoint.
"""
import json
import os
import re
import subprocess
from pathlib import Path

NATIVE_ROOT = Path(__file__).resolve().parent.parent
WS_ROOT = NATIVE_ROOT.parent
CPP_ROOT = WS_ROOT / "lsw2-cpp"
JOBS_ROOT = WS_ROOT / "lsw2-repair-checkpoint" / "worker-records" / "jobs"

BIOS_SWI_NAMES = {
    "SoftReset", "Sqrt", "IntrWait", "VBlankIntrWait", "Halt",
    "CpuSet", "CpuFastSet", "GetCRC16", "IsDebugger", "BitUnPack",
    "LZ77UnCompReadNormalWrite8bit", "LZ77UnCompReadByCallbackWrite16bit",
    "RLUnCompReadNormalWrite8bit", "RLUnCompReadByCallbackWrite16bit",
    "HuffUnCompReadByCallback", "WaitByLoop", "Div", "Mod",
}


def load_symbols():
    sym_addr = {}
    for sym_file in (CPP_ROOT / "config" / "usa").rglob("symbols.txt"):
        with open(sym_file, "r", errors="replace") as f:
            for line in f:
                m = re.match(r"(\S+)\s+kind:function\S*\s+addr:0x([0-9a-f]+)", line)
                if m:
                    sym_addr[m.group(1)] = int(m.group(2), 16)
    return sym_addr


def load_branch_sources():
    branches = [
        "origin/main",
        "fork/exc/steering-20261124",
        "fork/exc/steering-20261202",
        "fork/exc/steering-20261114",
        "fork/exc/steering-20261115",
    ]
    out_map = {}
    for br in branches:
        try:
            raw = subprocess.check_output(
                ["git", "-C", str(CPP_ROOT), "ls-tree", "-r", "--name-only", br, "src/auto/"],
                stderr=subprocess.DEVNULL,
            ).decode()
        except subprocess.CalledProcessError:
            continue
        for line in raw.splitlines():
            m = re.search(r"((?:func_[0-9a-f]{8}|[A-Za-z0-9_]+)\.(?:c|cpp))$", line)
            if m:
                stem = m.group(1).rsplit(".", 1)[0]
                out_map.setdefault(stem, f"{br}:{line}")
    return out_map


def scan_source_flags(text):
    return {
        "has_mmio": ("0x0400" in text or "0x400" in text),
        "has_m2c_field": ("M2C_FIELD" in text),
        "has_u32_cast": ("(u32)" in text or "(s32)" in text or "M2C_FIELD" in text),
    }


def find_best_job_source(addr_hex):
    if not JOBS_ROOT.is_dir():
        return None
    jdirs = sorted(
        [p for p in JOBS_ROOT.iterdir() if p.is_dir() and p.name.startswith(f"func-{addr_hex}-")],
        key=lambda p: p.stat().st_mtime,
        reverse=True,
    )
    if not jdirs:
        return None

    best_cand = None
    best_scored = None
    fallback = None

    for jd in jdirs:
        sc_dir = jd / "scratch"
        if not sc_dir.is_dir():
            continue
        co = sc_dir / "CLOSEOUT.md"
        score = None
        shape = None
        is_cand = False
        final_src = None
        if co.is_file():
            txt = co.read_text(errors="replace")
            if re.search(r"\bcandidate-match\b", txt, re.I):
                is_cand = True
            m_sc = re.search(r"(?:best(?:\s+aligned)?\s+score|aligned\s+score)\s*[:=]?\s*\*{0,2}(\d+)", txt, re.I)
            if m_sc:
                score = int(m_sc.group(1))
            m_sh = re.search(r"\bshape\s*[:=]?\s*\*{0,2}(\d+)", txt, re.I)
            if m_sh:
                shape = int(m_sh.group(1))
            m_fp = re.search(r"scratch/(func_[0-9a-f]{8}\.(?:c|cpp))", txt)
            if m_fp and (sc_dir / m_fp.group(1)).is_file():
                final_src = sc_dir / m_fp.group(1)

        if final_src is None:
            for ext in (".cpp", ".c"):
                p = sc_dir / f"func_{addr_hex}{ext}"
                if p.is_file():
                    final_src = p
                    break
        if final_src is None:
            for cand_name in ("seed_from_prior_best.cpp", "seed_from_prior_best.c", "clean_best.c", "zs.c"):
                p = sc_dir / cand_name
                if p.is_file():
                    final_src = p
                    break
        if final_src is None:
            cfiles = sorted([p for p in sc_dir.iterdir() if p.suffix in (".c", ".cpp")])
            if cfiles:
                final_src = cfiles[0]

        if final_src is None:
            continue

        info = {
            "path": str(final_src),
            "job": jd.name,
            "score": 0 if is_cand else score,
            "shape": 0 if is_cand else shape,
            "candidate_match": is_cand,
        }
        if is_cand:
            best_cand = info
            break
        if score is not None:
            if best_scored is None or score < best_scored["score"]:
                best_scored = info
        elif fallback is None:
            fallback = info

    return best_cand or best_scored or fallback


def main():
    report = json.loads((CPP_ROOT / "build" / "usa" / "report.json").read_text())
    sym_addr = load_symbols()
    branch_map = load_branch_sources()
    head_sha = subprocess.check_output(["git", "-C", str(CPP_ROOT), "rev-parse", "HEAD"]).decode().strip()

    functions = []
    counts = {"head": 0, "branch": 0, "job": 0, "missing": 0}
    bytes_by_tier = {"head": 0, "branch": 0, "job": 0, "missing": 0}
    sdk_total = 0

    for unit in report["units"]:
        for fn in unit.get("functions", []):
            name = fn["name"]
            size = int(fn["size"])
            pct = float(fn.get("fuzzy_match_percent") or 0.0)
            addr = sym_addr.get(name)
            if addr is None:
                m = re.match(r"func_([0-9a-f]{8})", name)
                addr = int(m.group(1), 16) if m else 0

            if not (0x01FF8000 <= addr < 0x020C0000):
                sdk_total += 1
                continue

            addr_hex = f"{addr:08x}"
            head_c = CPP_ROOT / "src" / "auto" / f"{name}.c"
            head_cpp = CPP_ROOT / "src" / "auto" / f"{name}.cpp"

            entry = {
                "name": name,
                "addr": f"0x{addr_hex}",
                "size": size,
                "unit": unit["name"],
                "matched_on_head": pct >= 100.0,
                "is_cpp": False,
                "has_mmio": False,
                "has_m2c_field": False,
                "has_u32_cast": False,
                "source_tier": "missing",
                "source_ref": None,
                "best_score": None,
                "best_shape": None,
                "notes": "",
            }

            if head_c.is_file() or head_cpp.is_file():
                p = head_cpp if head_cpp.is_file() else head_c
                txt = p.read_text(errors="replace")
                entry["source_tier"] = "head"
                entry["source_ref"] = str(p)
                entry["is_cpp"] = (p.suffix == ".cpp")
                entry.update(scan_source_flags(txt))
            elif name in branch_map:
                ref = branch_map[name]
                br, rel = ref.split(":", 1)
                txt = subprocess.check_output(["git", "-C", str(CPP_ROOT), "show", f"{br}:{rel}"]).decode(errors="replace")
                entry["source_tier"] = "branch"
                entry["source_ref"] = ref
                entry["is_cpp"] = rel.endswith(".cpp")
                entry.update(scan_source_flags(txt))
            else:
                job_info = find_best_job_source(addr_hex)
                if job_info:
                    p = Path(job_info["path"])
                    txt = p.read_text(errors="replace")
                    entry["source_tier"] = "job"
                    entry["source_ref"] = job_info["path"]
                    entry["is_cpp"] = (p.suffix == ".cpp")
                    entry["best_score"] = job_info["score"]
                    entry["best_shape"] = job_info["shape"]
                    entry["notes"] = f"from {job_info['job']}" + (" (candidate-match)" if job_info["candidate_match"] else "")
                    entry.update(scan_source_flags(txt))
                else:
                    if name in BIOS_SWI_NAMES:
                        entry["notes"] = "BIOS SWI stub -> implement in src/hle/"
                    elif addr < 0x02000000:
                        entry["notes"] = "ITCM hand-written ARM asm -> M2 C rewrite"
                    else:
                        entry["notes"] = "tiny stub -> M2 C rewrite"

            tier = entry["source_tier"]
            counts[tier] += 1
            bytes_by_tier[tier] += size
            functions.append(entry)

    functions.sort(key=lambda x: int(x["addr"], 16))
    total_fns = len(functions)
    total_bytes = sum(bytes_by_tier.values())

    manifest = {
        "lsw2_cpp_head": head_sha,
        "game_scope": "ARM9 main (<0x020c0000) + ITCM (0x01ff8000..0x01ffffff)",
        "summary": {
            "total_game_functions": total_fns,
            "total_game_bytes": total_bytes,
            "sdk_functions_excluded_to_hle": sdk_total,
            "counts_by_tier": counts,
            "bytes_by_tier": bytes_by_tier,
            "cpp_files": sum(1 for f in functions if f["is_cpp"]),
            "mmio_files": sum(1 for f in functions if f["has_mmio"]),
            "m2c_field_files": sum(1 for f in functions if f["has_m2c_field"]),
        },
        "functions": functions,
    }

    (NATIVE_ROOT / "config" / "source_manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")

    # Write human-readable missing_and_audit.md
    lines = [
        "# Missing Sources & Audit List",
        "",
        f"Generated from `lsw2-cpp` (`{head_sha[:8]}`). Total ARM9 game functions: **{total_fns}** (`{total_bytes:,}` B); SDK functions routed to HLE: **{sdk_total}**.",
        "",
        "## Coverage by Source Tier",
        f"- `head` (matched in `lsw2-cpp/src/auto/`): **{counts['head']}** fns (`{bytes_by_tier['head']:,}` B)",
        f"- `branch` (matched on `origin/main` or `fork/exc/*`): **{counts['branch']}** fns (`{bytes_by_tier['branch']:,}` B)",
        f"- `job` (C/C++ in `worker-records/jobs/`): **{counts['job']}** fns (`{bytes_by_tier['job']:,}` B)",
        f"- `missing` (needs M2 rewrite or HLE SWI): **{counts['missing']}** fns (`{bytes_by_tier['missing']:,}` B)",
        "",
        "## Missing C Source (M2 / HLE)",
        "| Addr | Size | Name | Action |",
        "|---|---:|---|---|",
    ]
    for fn in sorted([f for f in functions if f["source_tier"] == "missing"], key=lambda x: -x["size"]):
        lines.append(f"| `{fn['addr']}` | {fn['size']} B | `{fn['name']}` | {fn['notes']} |")

    lines += [
        "",
        "## Branch-Matched Functions (`branch` tier)",
        "| Addr | Size | Name | Ref |",
        "|---|---:|---|---|",
    ]
    for fn in sorted([f for f in functions if f["source_tier"] == "branch"], key=lambda x: -x["size"]):
        lines.append(f"| `{fn['addr']}` | {fn['size']} B | `{fn['name']}` | `{fn['source_ref']}` |")

    lines += [
        "",
        "## Job-Directory Functions (`job` tier, sorted by size)",
        "| Addr | Size | Name | Best Score / Shape | Notes |",
        "|---|---:|---|---|---|",
    ]
    for fn in sorted([f for f in functions if f["source_tier"] == "job"], key=lambda x: -x["size"]):
        sc = f"{fn['best_score']} / s{fn['best_shape']}" if fn["best_score"] is not None else "?"
        lines.append(f"| `{fn['addr']}` | {fn['size']} B | `{fn['name']}` | {sc} | {fn['notes']} |")

    (NATIVE_ROOT / "config" / "missing_and_audit.md").write_text("\n".join(lines) + "\n")

    print(json.dumps(manifest["summary"], indent=2))


if __name__ == "__main__":
    main()
