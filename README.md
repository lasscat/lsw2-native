# lsw2-native

A **100% pure native C11/C++17 port** of *LEGO Star Wars II: The Original Trilogy* (Nintendo DS, USA / `AL7E`), built directly from the decompiled game source in `../lsw2-cpp` — **zero ARM-to-C static lifting and zero hybrid fallback** in the final binary.

## Starting Decomp Coverage

From `../lsw2-cpp/build/usa/report.json` (`HEAD = d810d585`):

- **3,691** total ARM9 game functions (`< 0x020c0000` + ITCM, `806,440 B`, **0 overlays**):
  - **3,593** (`704,972 B`, `97.34%` fns / `87.42%` B): byte-matched on `HEAD`
  - **+18** (`24,440 B`): byte-matched on `origin/main` or `fork/exc/*` branches
  - **+60** (`75,740 B`): decompiled C/C++ in `../lsw2-repair-checkpoint/worker-records/jobs/` (mostly logic-complete, blocked only on matching-compiler walls)
  - **20** (`1,288 B`, `0.16%` B): no C source yet (`18` 4–6 B BIOS SWI stubs, `1` 20 B stub `func_02001070`, and `1` `1,192 B` hand-written ARM ITCM decompressor `func_01ff8000`)
- **237,956 / 237,956 B (`100%`)** of data/rodata matched.
- NitroSDK / MSL functions (`>= 0x020c0000`, `1,072` functions) are replaced by native C HLE shims (`src/hle/`), reusing and adapting the melonDS-verified hardware runtime and SDL3/headless backends from `../lsw2port`.

## Quickstart

```sh
cd /Users/solenoid/Documents/lsw2updatefable/lsw2-native

# Regenerate the read-only inventory from ../lsw2-cpp and worker-records
python3 tools/harvest_inventory.py

# Generate disjoint 10-function plumbing batches for a DeepSeek / cheap-agent swarm
python3 tools/make_batches.py --filter cpp --batch-size 10 --wave cpp-lower --dry-run
```

To start building **M1 (Core Runtime & 20-Function Canary Spike)** in a fresh session, open [`PROMPTS.md`](PROMPTS.md) and paste **Prompt 0 (Master Kickoff)** or **Prompt M1**.

## Repository Guide

- [`ARCHITECTURE.md`](ARCHITECTURE.md) — Why 64-bit naive compilation fails and how the **32-bit NDS Virtual Arena** solves it cleanly for a 100% native binary.
- [`ROADMAP.md`](ROADMAP.md) — Milestones `M0`–`M8`, model tiers (Opus/Neon vs DeepSeek/Flash swarm), and exit gates.
- [`AGENTS.md`](AGENTS.md) — Workspace boundaries, hard gates, and model routing rules for every agent runtime.
- [`SWARM.md`](SWARM.md) — How to run cheap/smaller agents (DeepSeek V3/R1, DeepSeek Coder, Flash, Haiku) safely on mechanical plumbing waves.
- [`WORKER_DEEPSEEK.md`](WORKER_DEEPSEEK.md) — 1-page unambiguous plumbing cookbook for swarm workers.
- [`PROMPTS.md`](PROMPTS.md) — Copy-pasteable prompts for every milestone, swarm wave, and triage pass.
- [`STATUS.md`](STATUS.md) — Current milestone state and harvested counts.
- [`include/ds_compat_spec.h`](include/ds_compat_spec.h) — C11 interface specification for M1 to implement.
- [`config/source_manifest.json`](config/source_manifest.json) & [`config/missing_and_audit.md`](config/missing_and_audit.md) — Per-function source map and audit list.
