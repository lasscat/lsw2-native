# Copy-Pasteable Prompts — `lsw2-native`

Paste the matching prompt into a fresh session started in `/Users/solenoid/Documents/lsw2updatefable/lsw2-native`.

---

## Prompt 0 — Master Kickoff (Start Right Here for M1)
**Recommended model:** `Opus 5.5 (xhigh)` or `Gemini 4 Neon (High)`

```text
We are building `lsw2-native` at `/Users/solenoid/Documents/lsw2updatefable/lsw2-native`: a 100% pure native C11/C++17 port of LEGO Star Wars II (NDS USA), with ZERO ARM-to-C static lifting in the final binary.

First read `README.md`, `ARCHITECTURE.md`, `ROADMAP.md`, `AGENTS.md`, `include/ds_compat_spec.h`, and `STATUS.md`.
Also inspect (READ-ONLY) `../lsw2-cpp/include/m2c.h`, `../lsw2-cpp/include/m2c_protos.h`, `../lsw2-cpp/src/auto/` (examples of plain C, `M2C_FIELD`, MMIO DIV/SQRT/G3, and `.cpp` vcall files), and `../lsw2port/runtime/nitro-pc/` + `../lsw2port/platform/` to see the existing hardware runtime and platform boundary.

Execute **Milestone M1 (Core Runtime Spec & 20-Function Canary Spike)**:
1. Finalize the immutable header contract in `include/`: `ds_types.h`, `ds_compat.h`, `ds_mem.h`, `ds_mmio.h`, `ds_vcall.h`, and `game_protos.h` (auto-extracted/normalized from `../lsw2-cpp`). Keep the 32-bit NDS virtual arena design (`ds_ptr = uint32_t`, `g_ds_mem`) so all offsets and ROM data match DS 1:1.
2. Build `tools/convert_tu.py` (deterministic AST/regex pre-converter from `../lsw2-cpp` or job scratch files into `src/game/func_XXXXXXXX.c`) and `tools/check_unit.py` (strict clang C11/C++17 single-TU compile + policy lint gate).
3. Update `WORKER_DEEPSEEK.md` if any macro name changed from `ds_compat_spec.h` so the upcoming DeepSeek swarm has an exact 1:1 cookbook.
4. Set up root `CMakeLists.txt` and convert 20 diverse canary functions from `config/source_manifest.json` (plain C, `M2C_FIELD`, MMIO DIV/SQRT/GX, `.cpp` vcalls, `u32` pointer math), verify all 20 pass `tools/check_unit.py` and build cleanly, and update `STATUS.md`.

Hard rule: NEVER edit anything inside `../lsw2-cpp`, `../lsw2port`, or `../lsw2-repair-checkpoint`.
```

---

## Prompt M2 — Rewrite the 3 ITCM Hand-Asm Functions & Audit Outliers
**Recommended model:** `Opus 5.5` or `Gemini 4 Neon (High)`

```text
Read `AGENTS.md`, `ROADMAP.md`, `STATUS.md`, and `config/missing_and_audit.md`.

Execute **Milestone M2**:
1. Inspect (READ-ONLY) the disassembly and prior closeouts in `../lsw2-cpp` and `../lsw2-repair-checkpoint/worker-records/jobs/` for the missing/asm functions:
   - `func_01ff8000` (1,192 B ITCM hand-asm bitstream decompressor)
   - `func_01ffd324` (356 B ITCM hand-asm)
   - `func_01ffd2c8` (92 B ITCM hand-asm)
   - `func_02001070` (20 B stub) and `func_0207c438` (16 B stub)
2. Write clean, exact native C11 implementations in `src/game/` using `include/ds_compat.h`.
3. Audit `func_0204f7dc` (480 B, prior score 38) and `func_0203c17c` (15,548 B, largest function in the game) against their ARM disassembly in `../lsw2-cpp/build/usa/asm/` to verify there are no missing cases, wrong constants, or inverted conditions, and convert them into `src/game/`.
4. Verify all 7 files pass `python3 tools/check_unit.py <name>` and add unit tests for `func_01ff8000` decompression against known ROM/test vectors. Update `STATUS.md`.
```

---

## Prompt M3 (Coordinator) — Run Wave A (Auto-Convert) + DeepSeek Plumbing Swarms
**Recommended model:** `Sonnet` / `Neon` coordinator + `DeepSeek` / `Flash` / `Haiku` workers

```text
Read `AGENTS.md`, `ROADMAP.md`, `SWARM.md`, `WORKER_DEEPSEEK.md`, and `STATUS.md`.

Execute **Milestone M3 (Bulk Game Code Plumbing)**:
1. **Wave A (0 LLM cost)**: Run `tools/convert_tu.py` over all 3,691 game functions listed in `config/source_manifest.json` (preferring `head` -> `branch` -> `job` best source). Run `tools/check_unit.py --all` and write failing functions to `work/wave_a_failed.txt`.
2. Generate disjoint 10-function batches via `tools/make_batches.py --from-list work/wave_a_failed.txt --batch-size 10 --wave waveB`.
3. Dispatch waves of DeepSeek/cheap swarm workers (or print the ready-to-run batch commands/API script for me), keeping `include/` and `tools/` locked during each wave.
4. After each wave, collect passing files, update `include/game_protos.h` for any newly discovered shared prototypes, re-check `BLOCKED.txt`, and iterate Waves C/D/E until `cmake --build build --target lsw2game` compiles and archives all 3,691/3,691 game functions with 0 errors.
```

---

## Prompt M3 (Swarm Worker) — Paste into a DeepSeek / Flash / Haiku Worker
**Recommended model:** `DeepSeek V3` / `DeepSeek Coder` / `Gemini Flash` / `Haiku`

```text
Follow `/Users/solenoid/Documents/lsw2updatefable/lsw2-native/WORKER_DEEPSEEK.md` strictly.
Your assigned batch is: `/Users/solenoid/Documents/lsw2updatefable/lsw2-native/work/batches/<WAVE>-B001`

1. Read `batch.json` in that batch dir.
2. Convert only the listed `src/game/func_*.c` files to pass `python3 /Users/solenoid/Documents/lsw2updatefable/lsw2-native/tools/check_unit.py <func_name>`.
3. Never edit `include/`, `tools/`, `CMakeLists.txt`, or `../lsw2-cpp`.
4. Max 3 attempts per function; if still failing, revert that file, append 1 line to `<batch_dir>/BLOCKED.txt`, and continue.
5. Report PASSED and BLOCKED lists when done.
```

---

## Prompt M4 — Native HLE, Data Arena Loader & Platform Wiring
**Recommended model:** `Opus 5.5` or `Gemini 4 Neon (High)`

```text
Read `AGENTS.md`, `ARCHITECTURE.md`, `ROADMAP.md`, and `STATUS.md`.
Inspect (READ-ONLY) `../lsw2port/runtime/nitro-pc/`, `../lsw2port/platform/`, `../lsw2port/frontend/main.c`, `../lsw2-cpp/config/usa/arm9/symbols.txt`, and `../lsw2-cpp/src/data/`.

Execute **Milestone M4**:
1. Generate `src/data/` arena initializer (loading `.data`/`.rodata`/`.bss` into `g_ds_mem` at exact NDS addresses `0x01ff8000`, `0x02000000`, `0x027e0000`) and `src/hle/ds_fn_table.c` mapping every NDS function address in `symbols.txt` to its compiled native C function pointer.
2. Implement `src/hle/` native C shims for all NitroSDK / MSL functions (`>= 0x020c0000` referenced by game code) and the 18 BIOS SWIs (`Div`, `Sqrt`, `CpuSet`, `CpuFastSet`, `LZ77UnComp*`, `RLUnComp*`, `HuffUnComp*`, `IntrWait`, `VBlankIntrWait`, etc.).
3. Import and wire the SDL3 + Headless platform backends and PPU/GX/SND/CARD hardware emulation from `../lsw2port` into `src/platform/` and `src/hle/`, with **zero** `arm2c` lifted code.
4. Link `build/lsw2-native-headless` and `build/lsw2-native` and confirm clean builds. Update `STATUS.md`.
```

---

## Prompt M5 — Full-Game Boot & 100% melonDS Logic Parity
**Recommended model:** `Opus 5.5 (xhigh)` or `Gemini 4 Neon (High)` (with DeepSeek triage helpers for prototype fixes)

```text
Read `AGENTS.md`, `ROADMAP.md`, `STATUS.md`, and (READ-ONLY) `../lsw2port/docs/parity.md` and `../lsw2port/tools/parity.py`.

Execute **Milestone M5**:
1. Run `lsw2-native-headless` with the owner's local ROM (`LSW2_ROM`) to boot to the intro, title screen, and New Game -> first level.
2. Adapt `parity.py` for `lsw2-native` so it compares `g_ds_mem` (ITCM + 4 MB Main RAM + DTCM) against melonDS 1.1 at frame checkpoints.
3. Diagnose and fix any divergence (struct packing, sign extension, vtable slot index, MMIO side effect, or HLE timing) until `boot-menu`, first level, and all 74 level slots pass parity with **0 lifted ARM functions**. Update `STATUS.md`.
```

---

## Prompt M6 & M7 — Desktop Packaging & Native Enhancements
**Recommended model:** `Sonnet` (M6) / `Opus` (M7)

```text
Read `ROADMAP.md` and `STATUS.md`.
For M6: Package `LSW2Native.app` on macOS (with ROM picker, SHA-1 check, saves, gamepad remapping) and add Linux/Windows CMake presets; verify parity stays green.
For M7: Add opt-in 60 FPS, widescreen, Metal/SDL_GPU hardware 3D renderer, and texture replacement packs while keeping faithful-mode parity 100% identical.
```
