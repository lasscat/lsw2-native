# Workspace Entry & Agent Rules — `lsw2-native`

Read this first in every coordinator or worker session.

## 1. Hard Boundaries (All Agents)

1. **Read-only on sibling repos**: NEVER edit, create, or delete files inside:
   - `/Users/solenoid/Documents/lsw2updatefable/lsw2-cpp`
   - `/Users/solenoid/Documents/lsw2updatefable/lsw2port`
   - `/Users/solenoid/Documents/lsw2updatefable/lsw2-repair-checkpoint`
   Read from them only when importing/converting source or inspecting parity/hardware behavior.
2. **No ROMs or ROM-derived binaries in Git**: Never commit `.nds`, lifted C, raw dumps, or save files.
3. **100% pure native code**: Never introduce ARM-to-C lifted functions (`arm2c`) into `lsw2-native` application targets.
4. **Never invent or alter game logic**: Plumbing workers only convert 32-bit NDS types/casts/offsets/MMIO/vcalls to `ds_compat` macros. If a function looks incomplete or buggy in the source, mark it `BLOCKED` and escalate to an Architect.
5. **Single-function file isolation during swarms**: Every game function lives in its own file `src/game/func_XXXXXXXX.c` (or `.cpp` only if needed before lowering). Swarm workers edit **only** their assigned batch files and **never** touch `include/`, `tools/`, or `CMakeLists.txt`.

## 2. Automated Verification Gates

- **Per-function gate (M1–M3)**: `python3 tools/check_unit.py <func_name>` must exit `0` (strict C11/C++17 compile with `-Wall -Werror=implicit-function-declaration -Werror=int-conversion` and policy lint checking for banned raw `M2C_FIELD`, `long` abuse, raw `0x0400xxxx` dereferences, or `(u32)ptr` casts).
- **Wave gate (M3)**: `python3 tools/verify_wave.py <batch_dir>` verifies every file in the batch independently before integrating.
- **Full-game parity gate (M5+)**: `parity.py` against melonDS RAM checkpoints (adapted from `../lsw2port/tools/parity.py`).

## 3. Model Selection Policy

- **Architect (Opus / Gemini Neon High)**: `M1`, `M2`, `M4`, `M5` debugging, `M7`. Never burn cheap swarm tokens designing `include/` headers or debugging subtle parity drift.
- **Swarm Workers (DeepSeek V3/Coder/R1, Gemini Flash, Haiku)**: `M3` plumbing waves (`B`, `C`, `D`, `E`) and `M8` mechanical struct-field renames once headers are locked. Follow [`WORKER_DEEPSEEK.md`](WORKER_DEEPSEEK.md).
- **Coordinator**: Runs `tools/make_batches.py`, launches disjoint workers, runs `tools/verify_wave.py`, merges green files, and routes repeated failures (`>= 2` failed attempts) to an Architect.
