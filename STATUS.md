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
    - [`include/ds_types.h`](include/ds_types.h) (`s8..u64`, `vs8..vu64`, `fx32/fx16`, `ds_ptr = uint32_t`, `ds_vec3`, static size asserts)
    - [`include/ds_mem.h`](include/ds_mem.h) (`DsArena g_ds_mem`, `ds_va_to_host`/`ds_host_to_va`, `DS_PTR`, `DS_FIELD_R/W/PTR`, `DS_ADDR`, `DS_GLOBAL`, scratch stack `ds_stack_mark/alloc/restore`)
    - [`include/ds_mmio.h`](include/ds_mmio.h) (`DS_MMIO_R8/16/32/64`, `DS_MMIO_W8/16/32/64`, `DS_REG_*`, bit-exact `ds_hw_div32/64`, `ds_hw_rem32/64`, `ds_hw_sqrt32/64`)
    - [`include/ds_vcall.h`](include/ds_vcall.h) (`ds_lookup_fn`/`ds_register_fn`, `DS_VCALL`, `DS_ICALL`, `DS_ICALL0`)
    - [`include/ds_compat.h`](include/ds_compat.h) (umbrella header)
    - Auto-generated [`include/ds_symbols.h`](include/ds_symbols.h) (`6,683` symbol addresses) and [`include/game_protos.h`](include/game_protos.h) (`4,762` normalized 32-bit NDS ABI prototypes; `ds_` prefix for libc collisions) via [`tools/gen_headers.py`](tools/gen_headers.py).
  - Implemented core native runtime in [`src/hle/ds_runtime.c`](src/hle/ds_runtime.c) and root [`CMakeLists.txt`](CMakeLists.txt) (`lsw2runtime`, `lsw2game`, `lsw2_canary_tests`).
  - Built deterministic pre-converter [`tools/convert_tu.py`](tools/convert_tu.py), strict single-TU compile + policy lint gate [`tools/check_unit.py`](tools/check_unit.py), and batch verifier [`tools/verify_wave.py`](tools/verify_wave.py).
  - Updated [`WORKER_DEEPSEEK.md`](WORKER_DEEPSEEK.md) to match the locked M1 ABI 1:1.
  - Converted & verified **20 diverse canary functions** (`src/game/`) spanning plain C (`func_01ff90a8`, `func_01ff9d4c`, `func_01ff9e38`, `func_01ff9f20`), `M2C_FIELD` (`func_01ff84a8`, `func_02001778`, `func_020017d8`, `func_02001868`), MMIO DIV/SQRT/GX/VCOUNT/POWCNT1 (`func_01ffa494`, `func_0200171c`, `func_02007eb4`, `func_02008f50`, `func_0200c38c`), lowered `.cpp` vcalls (`func_02001990`, `func_02003ac4`, `func_02004800`, `func_02004908`), `u32` pointer casts (`func_02008248`), `branch` tier (`func_02023c80`), and `job` tier (`func_01ff9c88`).
  - Verification: `python3 tools/check_unit.py --all` -> **20/20 PASS**; `cmake --build build` -> **0 warnings, 0 errors**; `ctest --test-dir build` -> **78/78 assertions PASS** ([`tests/canary_tests.c`](tests/canary_tests.c)).
- **M2 ⬜ Rewrite Missing ITCM Asm & Audit Outliers** — **NEXT UP** (use **Prompt M2** in [`PROMPTS.md`](PROMPTS.md))
- **M3 ⬜ Bulk Game Code Plumbing (Waves A–E)**
- **M4 ⬜ Native HLE, Data Arena Loader & Platform Wiring**
- **M5 ⬜ Full-Game Boot & 100% Logic Parity**
- **M6 ⬜ Desktop Polish & Multi-Platform**
- **M7 ⬜ Native Enhancements (60 FPS, Widescreen, GPU 3D)**
- **M8 ⬜ Optional Phase 2 Struct/Symbol Cleanup**
