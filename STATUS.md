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
- **M3 ⬜ Bulk Game Code Plumbing (Waves A–E)** — **NEXT UP** (use **Prompt M3** in [`PROMPTS.md`](PROMPTS.md))
- **M4 ⬜ Native HLE, Data Arena Loader & Platform Wiring**
- **M5 ⬜ Full-Game Boot & 100% Logic Parity**
- **M6 ⬜ Desktop Polish & Multi-Platform**
- **M7 ⬜ Native Enhancements (60 FPS, Widescreen, GPU 3D)**
- **M8 ⬜ Optional Phase 2 Struct/Symbol Cleanup**
