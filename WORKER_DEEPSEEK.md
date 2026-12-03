# Worker Playbook (DeepSeek / Flash / Haiku Swarm)

Your job is **pure mechanical C/C++ plumbing** for ONE batch of functions in `lsw2-native`.

## Strict Rules (Never Violate)
1. **Only edit** the `src/game/func_*.c` (or `.cpp`) files listed in your assigned `batch.json`.
2. **NEVER edit** `include/*`, `tools/*`, `CMakeLists.txt`, `src/hle/*`, `src/platform/*`, or anything in `../lsw2-cpp` or `../lsw2port`.
3. **NEVER change game logic** (keep all branches, math, bitmasks, loops, and call order identical).
4. **Verify every file** with:
   ```sh
   python3 /Users/solenoid/Documents/lsw2updatefable/lsw2-native/tools/check_unit.py <func_name>
   ```
5. **Max 3 attempts per function.** If `check_unit.py` still fails after 3 edits (e.g. a missing prototype in `include/game_protos.h` or an unclear C++ pattern), revert that single file to its batch start state, append `<func_name>: <1-line compiler error>` to `<batch_dir>/BLOCKED.txt`, and move to the next function.

---

## Exact 5-Pattern Conversion Cookbook

*(Use the exact header/macro names finalized in M1 under `include/`; until M1 updates them, they match `include/ds_compat_spec.h`.)*

### Pattern 1 — Types & `m2c.h` Removal
- Replace `#include "m2c.h"` with `#include "ds_compat.h"` (and `#include "game_protos.h"` if needed).
- Ensure `s32` / `u32` are `int32_t` / `uint32_t` (provided by `ds_compat.h`). Never use `long` for 32-bit values.

### Pattern 2 — `M2C_FIELD` Raw Offset Access
- **Read**: `M2C_FIELD(p, u32 *, 0x10)` -> `DS_FIELD_R(u32, p, 0x10)`
- **Write**: `M2C_FIELD(p, u16 *, 0x1a8) = val;` -> `DS_FIELD_W(u16, p, 0x1a8, val);`
- **Read-modify-write (`|=`, `&=`, `+=`)**:
  `M2C_FIELD(p, u16 *, 0x1a8) |= 0x200;` -> `DS_FIELD_R(u16, p, 0x1a8) |= 0x200;` (since `DS_FIELD_R` expands to an lvalue reference `*DS_PTR(...)`)
- **Pointer field**: `M2C_FIELD(p, Obj **, 0x24)` -> hold as `ds_ptr` (`DS_FIELD_R(ds_ptr, p, 0x24)`) and pass `DS_PTR(Obj, addr)` when dereferencing.

### Pattern 3 — Pointer <-> Integer Casts & ROM Data Addresses
- Never cast a host pointer to `(u32)` or `(s32)` or add byte offsets to a host pointer via `(s32)ptr + off`.
- Use `ds_ptr` (`uint32_t`) for any 32-bit NDS address stored in a struct/array/int:
  - `(Manager *)((s32)&data_02101a64 + idx * 0x38)` -> `ds_ptr mgr_va = DS_ADDR(data_02101a64) + (u32)idx * 0x38u;`
  - `NULL` checks on `ds_ptr`: `if (va != 0)`

### Pattern 4 — Hardware MMIO (`0x0400xxxx`)
Replace direct volatile pointer dereferences with `ds_mmio.h` helpers:
- `*(vu32 *)0x04000280 = x;` -> `DS_MMIO_W32(0x04000280, x);`
- `*(vu16 *)0x04000208` -> `DS_MMIO_R16(0x04000208)`
- Or inline hardware math blocks (DIV `0x04000280..0x040002a8`, SQRT `0x040002b0..0x040002b8`) directly with `ds_hw_div32/64` / `ds_hw_sqrt32/64` if specified in `ds_mmio.h`.

### Pattern 5 — Decl-Only C++ Virtual Calls (`unknownXX`)
Replace decl-only C++ class vtable calls (e.g. `mgr->unknown08(self)` at slot `0x08`) with `DS_VCALL`:
```c
/* Slot 0x08 takes (ds_ptr this_va, ds_ptr arg_va) and returns void */
DS_VCALL(mgr_va, 0x08, void (*)(ds_ptr, ds_ptr), mgr_va, self_va);
```
And if the entry function was `extern "C" void func_02xxxxxx(...)`, convert the file to clean C11 `void func_02xxxxxx(...)` once all virtual calls are lowered!

---

## Output Summary (When Batch Finishes)
Print only:
- Batch dir
- `PASSED`: list of functions that passed `tools/check_unit.py`
- `BLOCKED`: list of functions written to `BLOCKED.txt` (with 1-line error each)
