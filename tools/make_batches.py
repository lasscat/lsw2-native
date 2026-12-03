#!/usr/bin/env python3
"""Create disjoint 10-function plumbing batches for cheap/DeepSeek swarm workers."""
import argparse
import json
from pathlib import Path

NATIVE_ROOT = Path(__file__).resolve().parent.parent
MANIFEST_PATH = NATIVE_ROOT / "config" / "source_manifest.json"
BATCHES_ROOT = NATIVE_ROOT / "work" / "batches"


def main():
    ap = argparse.ArgumentParser(description="Build disjoint plumbing batches from source_manifest.json")
    ap.add_argument("--wave", required=True, help="Wave prefix, e.g. waveB")
    ap.add_argument("--filter", choices=["all", "mmio", "cpp", "m2c_field", "u32_cast", "job"], default="all")
    ap.add_argument("--from-list", help="Optional text file of function names (one per line) to batch")
    ap.add_argument("--batch-size", type=int, default=10)
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    manifest = json.loads(MANIFEST_PATH.read_text())
    fns = manifest["functions"]

    if args.from_list:
        wanted = {line.strip() for line in Path(args.from_list).read_text().splitlines() if line.strip() and not line.startswith("#")}
        selected = [f for f in fns if f["name"] in wanted]
    else:
        selected = [f for f in fns if f["source_tier"] != "missing"]
        if args.filter == "mmio":
            selected = [f for f in selected if f["has_mmio"]]
        elif args.filter == "cpp":
            selected = [f for f in selected if f["is_cpp"]]
        elif args.filter == "m2c_field":
            selected = [f for f in selected if f["has_m2c_field"]]
        elif args.filter == "u32_cast":
            selected = [f for f in selected if f["has_u32_cast"]]
        elif args.filter == "job":
            selected = [f for f in selected if f["source_tier"] == "job"]

    total = len(selected)
    num_batches = (total + args.batch_size - 1) // args.batch_size
    print(f"Selected {total} functions (filter={args.filter}) -> {num_batches} batches of <= {args.batch_size}")
    if args.dry_run:
        return

    for idx in range(num_batches):
        chunk = selected[idx * args.batch_size : (idx + 1) * args.batch_size]
        bname = f"{args.wave}-B{idx + 1:03d}"
        bdir = BATCHES_ROOT / bname
        bdir.mkdir(parents=True, exist_ok=True)
        batch_data = {
            "batch": bname,
            "wave": args.wave,
            "count": len(chunk),
            "functions": [
                {
                    "name": f["name"],
                    "addr": f["addr"],
                    "target_file": f"src/game/{f['name']}.c",
                    "source_tier": f["source_tier"],
                    "source_ref": f["source_ref"],
                    "is_cpp": f["is_cpp"],
                    "has_mmio": f["has_mmio"],
                    "has_m2c_field": f["has_m2c_field"],
                }
                for f in chunk
            ],
        }
        (bdir / "batch.json").write_text(json.dumps(batch_data, indent=2) + "\n")
        prompt = (
            f"Follow /Users/solenoid/Documents/lsw2updatefable/lsw2-native/WORKER_DEEPSEEK.md strictly.\n"
            f"Your assigned batch is: {bdir}\n\n"
            f"1. Read {bdir}/batch.json ({len(chunk)} functions).\n"
            f"2. Convert only those target src/game/*.c files so each passes "
            f"`python3 /Users/solenoid/Documents/lsw2updatefable/lsw2-native/tools/check_unit.py <func_name>`.\n"
            f"3. Never edit include/, tools/, CMakeLists.txt, or ../lsw2-cpp.\n"
            f"4. Max 3 attempts per function; if still failing, revert that file, append 1 line to {bdir}/BLOCKED.txt, and continue.\n"
            f"5. Reply with PASSED and BLOCKED lists.\n"
        )
        (bdir / "prompt.txt").write_text(prompt)

    print(f"Wrote {num_batches} batch directories under {BATCHES_ROOT}")


if __name__ == "__main__":
    main()
