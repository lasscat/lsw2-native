# Status — `lsw2-native`

Updated: 2026-12-03

## Milestones

- **M0 ✅ Source Inventory & Manifest**:
  - `tools/harvest_inventory.py` scanned `../lsw2-cpp` (`HEAD = d810d585`) and `../lsw2-repair-checkpoint/worker-records/jobs/`.
  - **3,691** ARM9 game functions (`< 0x020c0000` + ITCM, `806,440 B`, `0` overlays):
    - `3,593` (`704,972 B`) matched on `HEAD`
    - `18` (`24,440 B`) matched on `origin/main` or `fork/exc/*`
    - `60` (`75,740 B`) unmatched in `worker-records/jobs/`
    - `20` (`1,288 B`) missing C source (`18` BIOS SWIs, `1` 20 B stub `func_02001070`, `1` 1,192 B ITCM asm `func_01ff8000`)
    - Game breakdown: `369` `.cpp`, `235` MMIO (`0x0400xxxx`), `1,892` `M2C_FIELD` (`1,072` SDK functions routed to HLE)
  - Generated [`config/source_manifest.json`](config/source_manifest.json) and [`config/missing_and_audit.md`](config/missing_and_audit.md).
- **M1 ✅ Core Runtime Spec & 20-Function Canary Spike**:
  - Finalized immutable C11/C++17 header contract under `include/`:
    - [`include/ds_types.h`](include/ds_types.h), [`include/ds_mem.h`](include/ds_mem.h), [`include/ds_mmio.h`](include/ds_mmio.h), [`include/ds_vcall.h`](include/ds_vcall.h), [`include/ds_compat.h`](include/ds_compat.h), [`include/ds_symbols.h`](include/ds_symbols.h) (`6,683` symbols), [`include/game_protos.h`](include/game_protos.h) (`4,762` normalized prototypes) via [`tools/gen_headers.py`](tools/gen_headers.py).
  - Implemented core runtime [`src/hle/ds_runtime.c`](src/hle/ds_runtime.c), root [`CMakeLists.txt`](CMakeLists.txt), [`tools/convert_tu.py`](tools/convert_tu.py), [`tools/check_unit.py`](tools/check_unit.py), and [`tools/verify_wave.py`](tools/verify_wave.py).
  - Updated [`WORKER_DEEPSEEK.md`](WORKER_DEEPSEEK.md); converted & verified 20 diverse canary functions (`tests/canary_tests.c`: 78/78 assertions PASS).
- **M2 ✅ Rewrite Missing ITCM Asm & Audit Outliers**:
  - Clean pure C11 rewrites verified instruction-by-instruction against `../lsw2-cpp/build/usa/asm/`:
    - [`src/game/func_01ff8000.c`](src/game/func_01ff8000.c) (`1,192 B` ITCM hand-asm TT Games LZ+RLE+gamma7 bitstream decompressor with VRAM-safe halfword writes)
    - [`src/game/func_01ffd2c8.c`](src/game/func_01ffd2c8.c) (`92 B` ITCM `OS_IrqHandler`: IME gate, lowest pending `IE & IF` bit, IF ack, `OS_IRQTable[bit]` dispatch -> `func_01ffd324`)
    - [`src/game/func_01ffd324.c`](src/game/func_01ffd324.c) (`356 B` ITCM `OS_IrqHandler_ThreadSwitch`: `OSi_IrqThreadQueue` wakeup, highest-priority READY selection, `switchCallback`, `CP_SaveContext`/`OS_SaveContext`/`CPi_RestoreContext`/`OS_LoadContext`)
    - [`src/game/func_02001070.c`](src/game/func_02001070.c) (`20 B` length `>= 16` guard prologue falling through into `func_02001084`)
    - [`src/game/func_0207c438.c`](src/game/func_0207c438.c) (`16 B` C++ `-0x28` `this`-adjusting thunk to `func_0207c018`)
  - Audited against ARM disassembly and converted cleanly into C11:
    - [`src/game/func_0204f7dc.c`](src/game/func_0204f7dc.c) (`480 B` ray-plane intersection + `+/- 1/32` normal nudge; verified signed-shift `fx_mul(..., 0x80)`, constants `0x800`/`12`/`0x80`, and `flag ^ side` condition)
    - [`src/game/func_0203c17c.c`](src/game/func_0203c17c.c) (`15,548 B` largest function in the game; used best C++ source `func-0203c17c-20261117a-cpp`, verified all 8 direct callees, 2 global symbols, 3 vtable slots `0x24`/`0x2c`/`0x44`, all `.word` constants, 7-way outer switch `0..6`, hidden-out-pointer `func_02007eb4` ABI, 2-arg `func_02004b78` thunk ABI, and 19 `DS_STATIC_ASSERT` field offsets)
  - Verification: `python3 tools/check_unit.py --all` -> **27/27 PASS**; `cmake --build build` -> **0 warnings, 0 errors**; `ctest --test-dir build` -> **2/2 suites PASS** (`canary_tests`: 78 assertions, [`tests/m2_tests.c`](tests/m2_tests.c): 377 assertions including multi-vector `func_01ff8000` decompression coverage).
- **M3 🟡 Bulk Game Code Plumbing (Waves A–E)** — **Archive gate failed**
  - Wave A visited all **3,691** manifest entries: **3,646** conversions, **27** existing native files preserved, and **18** BIOS SWI entries deferred to HLE. The compile/lint gate passed **1,324 / 3,673** present units. [`work/wave_a_failed.txt`](work/wave_a_failed.txt) includes the **2,349** unit failures and **18** missing entries; all **2,367** are covered by **237** disjoint Wave B batches.
  - The first Wave B cohort ran five isolated OpenCode Go DeepSeek V4.1 Flash 1017 workers on **50** units. The independent batch gate confirmed **35** passing candidates; semantic review deferred candidates with unresolved call order, layout, or soft-float ABI. Applied **39** reviewed native fixes (including coordinator follow-ups) and **12** prototype corrections. All applied units and the allocator ABI smoke test passed.
   - After Wave B, **1,380 / 3,673** present units passed (**+56**, no regressions); the archive build exited **2**.
   - Wave C ran 15 disjoint DeepSeek V4.1 Flash 1017 batches on **150** still-failing MMIO-queue units. Concurrency was reduced to **10** after rate limits; the five deferred batches resumed in the same scratch directories and sessions. The independent compile/lint gate confirmed **133** candidates: **38** were integrated after semantic review, **95** were held, and **17** failed the candidate gate. No shared prototypes changed. A mock MMIO trace passed for the three prioritized DMA routines and `func_01ffd4c8`, across all four channels.
   - After Wave C, **1,418 / 3,673** present units pass (**+38**, no regressions); **2,255** still fail and **18** BIOS SWI entries remain source-less. The full unit gate exited **1**, and the `lsw2game` archive build exited **2** on remaining startup/rendering compile errors. Stopped without reverting the integrated fixes. Logs and lists are under `work/runs/m3-20261203T212817Z/wave-c/`. No new complete archive or parity proof; Waves D–E have not run.
   - A focused archive-blocker round ran five isolated DeepSeek V4.1 Flash 1017 workers (default variant). Integrated only `G3d_InitRenderState` and `NNS_G3dDraw` after original-ARM review, a **2/2** independent wave gate, and an isolated draw/init boundary trace. `Entry.c` was reviewed for evidence only and left unchanged. Held the SBC dispatcher for incompatible native handler signatures and the FIFO draft for an opcode-overwriting copy destination, missing reloads, and unresolved native dependencies. No shared prototypes changed.
   - Fresh gates: **1,420 / 3,673** present units pass (**+2**, no regressions), **2,253** fail, and **18** BIOS SWI entries remain source-less. Full unit gate exited **1**; the archive build exited **2**, stopping first at `Entry.c:7` (`mov` is not C). Stopped without reverting. The archive-blocker round's worker records, review, scripts, full logs and failure lists are under `work/runs/m3-20261203T212817Z/archive-blockers/`. No new archive or parity proof.
   - **Native ARM9 CRT0 Boot Contract (D1a/D2a/D3/D4, Checkpoint B0)**:
     - Added 1-bit DS hardware `DS_REG_IME` (`0x04000208..0x0400020B`) masking in [`src/hle/ds_runtime.c`](src/hle/ds_runtime.c) so `Entry`'s exact 32-bit `0x04000000` store latches `0` and native [`func_01ffd2c8.c`](src/game/func_01ffd2c8.c) reads `0` via `DS_MMIO_R32(DS_REG_IME)`.
     - Implemented pure C11 CRT0 boot runtime [`include/ds_boot.h`](include/ds_boot.h) + [`src/hle/ds_boot.c`](src/hle/ds_boot.c) (`ds_boot_fill32`, `ds_boot_uncompress_backward`, `ds_boot_autoload`, `ds_boot_call_static_initializers`, `ds_boot_crt0_memory`, `ds_boot_run`) and wired `lsw2_boot_contract_tests` into [`CMakeLists.txt`](CMakeLists.txt).
     - Retired the 5 ARM-only CRT0 files (`Entry.c`, `init_cp15.c`, `func_02000938.c`, `func_02000950.c`, `func_02000a0c.c`) from `src/game/` into `lsw2runtime` (`src/hle/ds_boot.c`).
     - Tracked M3/M4 manifest expansion item: **40 game C++ static constructors** (`__sinit_020e4c60`..`__sinit_020e5b4c`) referenced by `ARM9_CTOR_START` (`0x020FCBA0`) sit above M0's `< 0x020C0000` cutoff and must be harvested before Checkpoint B1 (pre-`ds_main`) parity.
     - Verification: `lsw2runtime` + `lsw2_boot_contract_tests` built with **0 warnings, 0 errors** and passed (`4,553` assertions, covering IME+`func_01ffd2c8`, BLZ backward decompression, Checkpoint B0/B1 memory/CPU state, autoload-before-BSS-clear, `0x027FFF9C`/`0x027E3FFC`, static-ctor walk, and `ds_main` return handling); isolated [`tests/m2_tests.c`](tests/m2_tests.c) regression passed (`377` assertions); `python3 tools/check_unit.py --all` -> **1,420 / 3,668** present units pass (**0 regressions**), **2,248** fail (`18` BIOS SWIs + `5` CRT0 units owned by `src/hle/`). `cmake --build build --target lsw2game` now advances past `Entry.c`, compiles `G3d_InitRenderState.c`, and stops at the held `G3d_RenderSBCCommands.c`.
- **M4 ⬜ Native HLE, Data Arena Loader & Platform Wiring**
- **M5 ⬜ Full-Game Boot & 100% Logic Parity**
- **M6 ⬜ Desktop Polish & Multi-Platform**
- **M7 ⬜ Native Enhancements (60 FPS, Widescreen, GPU 3D)**
- **M8 ⬜ Optional Phase 2 Struct/Symbol Cleanup**
