#!/usr/bin/env python3
"""Verify every function in a swarm batch directory independently via check_unit.py."""
import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_unit  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description="Verify all units listed in a batch directory's batch.json")
    ap.add_argument("batch_dir", help="Path to work/batches/<wave>-BXXX directory")
    args = ap.parse_args()

    bdir = Path(args.batch_dir)
    bjson = bdir / "batch.json"
    if not bjson.is_file():
        print(f"Error: {bjson} not found", file=sys.stderr)
        sys.exit(2)

    data = json.loads(bjson.read_text())
    passed = []
    failed = []

    for fn in data.get("functions", []):
        name = fn["name"]
        p = check_unit.resolve_unit_path(name)
        if not p:
            failed.append((name, "file not found"))
            continue
        ok, errs = check_unit.check_one(p)
        if ok:
            passed.append(name)
        else:
            first_line = errs[0].splitlines()[0] if errs else "unknown error"
            failed.append((name, first_line))

    print(f"Batch {data.get('batch', bdir.name)}: {len(passed)}/{len(passed) + len(failed)} passed")
    for name in passed:
        print(f"  PASS {name}")
    for name, err in failed:
        print(f"  FAIL {name}: {err}")

    sys.exit(0 if not failed else 1)


if __name__ == "__main__":
    main()
