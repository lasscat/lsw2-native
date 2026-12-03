# Swarm Playbook — Scaling Plumbing with Cheap / Smaller Agents (DeepSeek, Flash, Haiku)

This repository is engineered so that **cheap/dumber models can safely do 80%+ of the M3 plumbing** without causing merge conflicts, hallucinating APIs, or corrupting game logic.

## 1. Why Swarms Usually Fail — And How `lsw2-native` Prevents It

| Failure Mode | Prevention in `lsw2-native` |
|---|---|
| Agents fight over shared headers / `CMakeLists.txt` | **Locked headers during waves.** Workers may ONLY edit their assigned `src/game/func_XXXXXXXX.c` files. |
| Model invents non-existent helper macros | [`WORKER_DEEPSEEK.md`](WORKER_DEEPSEEK.md) gives an exact 5-pattern lookup table (`DS_FIELD_*`, `DS_MMIO_*`, `DS_VCALL`, `DS_ADDR`). |
| Silent logic bugs slip past review | `tools/check_unit.py` compiles with strict warnings-as-errors + regex lints for banned raw patterns. Any non-zero exit blocks integration. |
| Agent gets stuck in loops and burns budget | Hard **3-attempt rule** per function: after 3 failed `check_unit.py` runs, log 1 line to `BLOCKED.txt` and move on. |

---

## 2. Recommended Workflow per Wave (M3)

### Step A — Run the deterministic Python converter first (0 LLM cost!)
Before spawning *any* swarm, let `tools/convert_tu.py` (built in M1) mechanically convert all `3,691` files. Typically ~70–85% will pass `tools/check_unit.py` immediately.

### Step B — Generate disjoint 10-function batches for failures
```sh
cd /Users/solenoid/Documents/lsw2updatefable/lsw2-native

# Example: batch all functions failing check_unit.py after Wave A
python3 tools/make_batches.py --from-list work/wave_a_failed.txt --batch-size 10 --wave waveB

# Or batch by category from config/source_manifest.json:
python3 tools/make_batches.py --filter mmio --batch-size 10 --wave waveC
python3 tools/make_batches.py --filter cpp --batch-size 10 --wave waveD
```
Each batch directory `work/batches/<wave>-B001/` contains:
- `batch.json` — exact list of `10` functions and their source files
- `prompt.txt` — ready-to-paste prompt for one worker

### Step C — Launch workers in parallel (no shared files!)

Choose whichever runtime you prefer:

#### Option 1: Antigravity `/swarm` or Subagents
Paste `work/batches/<wave>-B001/prompt.txt` (or ask the coordinator: *"Run `/swarm` over `work/batches/waveB-B001`..`B010` using `WORKER_DEEPSEEK.md`"*). Each worker operates on its disjoint 10 files directly in `src/game/`.

#### Option 2: Claude Code / OpenCode / Codex Subagents
Spawn 5–12 parallel subagents (Haiku / Flash / DeepSeek model configured in runtime), passing each one **only**:
> `Follow /Users/solenoid/Documents/lsw2updatefable/lsw2-native/WORKER_DEEPSEEK.md. Batch: /Users/solenoid/Documents/lsw2updatefable/lsw2-native/work/batches/waveB-B001`

#### Option 3: Direct DeepSeek API / CLI Batch Runner (Zero IDE overhead)
If you want to burn cheap DeepSeek API tokens directly from terminal in a loop, create a tiny runner in `work/runs/` (gitignored) that:
1. Reads `WORKER_DEEPSEEK.md` + `include/ds_compat_spec.h` (or M1's `include/ds_types.h`, `ds_mem.h`, `ds_mmio.h`, `ds_vcall.h`) as the system prompt.
2. Loops over each `func_XXXXXXXX.c` in `batch.json` **one function per API call** (keeping context tiny, <4K tokens!).
3. Writes the returned C file, runs `python3 tools/check_unit.py func_XXXXXXXX`, and feeds compiler errors back up to 2 retries.
4. Logs failures to `BLOCKED.txt` for an Opus/Neon pass.

> **Pro tip for DeepSeek**: Small models perform **dramatically better** when given **1 function per prompt** (with the exact `check_unit.py` compiler error on retry) rather than 10 files in a multi-turn agentic loop.

---

## 3. Coordinator Triage After Each Wave

1. Run `python3 tools/check_unit.py --all` (or `verify_wave.py`) to collect exact pass/fail lists.
2. Commit all passing files in clean batches (`git add src/game/... && git commit -m "M3 waveB: convert N functions"`).
3. Group `BLOCKED.txt` failures by root cause (e.g., missing shared struct/proto vs tricky C++ pattern):
   - Missing proto in `include/game_protos.h` -> update `game_protos.h` once, re-run `check_unit.py` on the whole blocked list!
   - Genuine edge case (`<= 5%` of functions) -> hand off to 1 Opus/Neon session.
