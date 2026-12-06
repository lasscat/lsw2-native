# Roadmap — `lsw2-native`

Each milestone has a single owner tier, concrete deliverables, and an objective pass gate. Never advance past a gate without running its check.

## Model Tiering Strategy

| Tier | Models | Use For |
|---|---|---|
| **Architect** | Opus / Gemini Neon (High) | Runtime spec (`include/*.h`), converter/verifier tooling, 3 ITCM asm rewrites, HLE/PPU/GX integration, parity debugging |
| **Engineer** | Sonnet / Gemini Neon | Desktop packaging, cross-platform CMake, audio/save/input backends, wave triage |
| **Plumbing Swarm** | DeepSeek (V3 / R1 / Coder), Flash, Haiku | Disjoint 10-function batches converting C/C++ files to `ds_compat` macros, fixing compile warnings/errors against `tools/check_unit.py` |

---

## Milestones

| # | Milestone | Owner Tier | Deliverables | Exit Gate / Verification |
|---|---|---|---|---|
| **M0 ✅** | **Source Inventory & Manifest** | Script | `tools/harvest_inventory.py`, `config/source_manifest.json`, `config/missing_and_audit.md` | Manifest accounts for all `3,691` ARM9 game functions (`< 0x020c0000` + ITCM) and `1,462` data files |
| **M1** | **Core Runtime Spec & 20-Fn Canary Spike** | Architect (Opus / Neon High) | Implement `include/ds_types.h`, `include/ds_mem.h`, `include/ds_mmio.h`, `include/ds_vcall.h`, `tools/convert_tu.py` (deterministic pre-converter), `tools/check_unit.py` (single-TU compile+lint gate), root `CMakeLists.txt`, and 20 diverse canary functions (plain C, `M2C_FIELD`, MMIO DIV/SQRT, `.cpp` vcall, `u32` pointer math) | `cmake --build build` passes; all 20 canaries pass `tools/check_unit.py` + unit/differential tests |
| **M2** | **Rewrite Missing ITCM Asm & Audit Outliers** | Architect (Opus / Neon High) | Clean native C implementations for `func_01ff8000` (`1,192 B` bitstream decompressor), `func_01ffd324` (`356 B`), `func_01ffd2c8` (`92 B`), `func_02001070` (`20 B`), `func_0207c438` (`16 B`), plus logic audit of `func_0204f7dc` (`480 B`) and `func_0203c17c` (`15,548 B`) | All 7 functions pass `tools/check_unit.py` and differential comparison against reference ROM execution |
| **M3** | **Bulk Game Code Plumbing (Waves A–E)** | Script + **DeepSeek Swarm** | **Wave A**: `tools/convert_tu.py` over all `3,691` game functions.<br>**Wave B**: Swarm fixes remaining compile errors / `u32` casts / `M2C_FIELD` (`1,892` game files use `M2C_FIELD`).<br>**Wave C**: Swarm lowers `235` MMIO (`0x0400xxxx`) game files.<br>**Wave D**: Swarm lowers `369` `.cpp` vcall game files to `DS_VCALL`.<br>**Wave E**: Reconcile `include/game_protos.h` & `src/data/` arena loader | `cmake --build build --target lsw2game` compiles & archives **all 3,691 / 3,691** game functions (`liblsw2game.a`) cleanly with `-Werror=implicit-function-declaration` and `0` unresolved game symbols |
| **M4** | **Native HLE, Data Loader & Platform Wiring** | Architect (Opus / Neon High) | Generate `src/hle/ds_fn_table.c` from `symbols.txt`; implement `src/hle/` for NitroSDK (`>= 0x020c0000`) + 18 BIOS SWIs + `src/data/` arena initializer; adapt PPU/GX/SND/CARD + SDL3 + Headless platform from `../lsw2port` | Pure native `build/lsw2-native-headless` and `build/lsw2-native` link cleanly with **0 lifted ARM code** |
| **M5** | **Full-Game Boot & 100% Logic Parity** | Architect + Swarm Triage | Boot intro -> title -> New Game -> first level -> all 74 level slots; fix any pointer-width, alignment, MMIO, or un-reconciled prototype divergence uncovered by parity | `parity.py boot-menu` and 74-level parity suite pass against melonDS with **0 ARM-lifted functions** |
| **M6 ✅** | **Desktop Polish (macOS)** | Engineer (Sonnet) | macOS `.app` bundle, native ROM picker, persistent input and display settings, atomic saves, audio pacing | Clean macOS arm64 desktop and headless builds, CTest, app smoke, and all M5 parity gates |
| **M7 ✅** | **Native Enhancements (macOS)** | Architect (Opus) | 60 Hz presentation, expanded widescreen view, 1×–4× internal 3D resolution, Metal/SDL_GPU rendering, texture packs, optional analog stick direction | Default M5 parity gates plus matched software and Metal replay captures |
| **M8** | **Optional Phase 2 Struct/Symbol Cleanup** | Swarm + Architect | Replace `DS_FIELD_*` with canonical C/C++ structs in `include/game_types.h` and give readable names to subsystems | Parity remains 100% green per refactored module |
