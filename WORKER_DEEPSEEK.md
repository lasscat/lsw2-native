# Worker Playbook (DeepSeek / Flash / Haiku Swarm)

Your job is **pure mechanical C/C++ plumbing** for ONE batch of functions in `lsw2-native`.

## Strict Rules (Never Violate)
1. **Only edit** the `src/game/func_*.c` (or `.cpp`) files listed in your assigned `batch.json`.
2. **NEVER edit** `include/*`, `tools/*`, `CMakeLists.txt`, `src/hle/*`, `src/platform/*`, or anything in `../lsw2-cpp`, `../lsw2port`, or `../lsw2-repair-checkpoint`.
3. **NEVER change game logic** (keep all branches, math, bitmasks, loops, and call order identical).
4. **Verify every file** with:
   ```sh
   python3 /Users/solenoid/Documents/lsw2updatefable/lsw2-native/tools/check_unit.py <func_name>
   ```
5. **Max 3 attempts per function.** If `check_unit.py` still fails after 3 edits (e.g. a prototype mismatch in `include/game_protos.h` or an unclear C++ pattern), revert that single file to its batch start state, append `<func_name>: <1-line compiler error>` to `<batch_dir>/BLOCKED.txt`, and move to the next function.

---

## Exact 6-Pattern Conversion Cookbook (Locked M1 ABI)

All finalized headers live in `include/`:
- `include/ds_compat.h` — umbrella header (`ds_types.h`, `ds_mem.h`, `ds_mmio.h`, `ds_vcall.h`, `ds_symbols.h`)
- `include/game_protos.h` — canonical 32-bit NDS ABI prototypes for all 4,762 ARM9 functions

### Pattern 1 — Includes, Types & Canonical Signatures
- Include BOTH headers at the top of every `src/game/<name>.c`:
  ```c
  #include "ds_compat.h"
  #include "game_protos.h"
  ```
- Remove `#include "m2c.h"`, `#include "engine.h"`, manual `typedef`s of `s8..u64`/`vu16..vu64`, and duplicate local `extern` prototypes or `extern ... data_XXXXXXXX;` declarations.
- **Exact-width types**: `s8/u8/s16/u16/s32/u32/s64/u64`, `ds_ptr` (`uint32_t`), `ds_vec3` (`{ s32 x, y, z; }`).
  - **NEVER** use host `long` or `M2C_UNK` (`check_unit.py` rejects both).
- Match your function's signature to `include/game_protos.h`:
  - DS pointer parameters & pointer return values are `ds_ptr` (`uint32_t`).
  - If the body dereferences a typed struct/array parameter `T *p`, bind a host pointer at entry:
    ```c
    void func_01ff90a8(ds_ptr self_va) {
        Owner *self = DS_PTR(Owner, self_va);
        ...
    ```
  - **CRITICAL (64-bit struct layout)**: Every pointer field inside a `struct` accessed via `DS_PTR(MyStruct, va)` MUST be `ds_ptr` (4 bytes), NEVER `void *` or `Foo *` (8 bytes on 64-bit host). `check_unit.py` rejects structs with `*` passed to `DS_PTR()`.
- DS functions whose names collide with C libc use a `ds_` prefix (`ds_memcpy`, `ds_memset`, `ds_memcmp`, `ds_strcpy`, `ds_strncpy`, `ds_strcat`, `ds_strchr`, `ds_sprintf`, `ds_vsnprintf`, `ds_fabs`, `ds_abort`, `ds_exit`, `ds_main`, `ds_Entry`).

### Pattern 2 — `M2C_FIELD` Raw Offset Access
- **Read**: `M2C_FIELD(p, u32 *, 0x10)` -> `DS_FIELD_R(u32, p, 0x10)`
- **Write**: `M2C_FIELD(p, u16 *, 0x1a8) = val;` -> `DS_FIELD_W(u16, p, 0x1a8, val);`
- **Read-modify-write (`|=`, `&=`, `+=`)**:
  `M2C_FIELD(p, u16 *, 0x1a8) |= 0x200;` -> `DS_FIELD_R(u16, p, 0x1a8) |= 0x200;` (`DS_FIELD_R` expands to an lvalue `*DS_FIELD_PTR(...)`)
- **Pointer field**: `M2C_FIELD(p, Obj **, 0x24)` -> `DS_FIELD_R(ds_ptr, p, 0x24)` / `DS_FIELD_W(ds_ptr, p, 0x24, va)`
- **Address of field**: `&M2C_FIELD(p, s32 *, 0x10)` -> `DS_FIELD_PTR(s32, p, 0x10)` (host pointer) or `p + 0x10u` (`ds_ptr`).

### Pattern 3 — Globals, Pointer Math & Local Stack Buffers (`ds_stack_alloc`)
- Never cast a host pointer to `(u32)` or `(s32)`, and never cast a `ds_ptr` directly to `(u16 *)` — use `DS_PTR(u16, va)`!
- **Global symbol address**: `&data_02101a64` -> `DS_ADDR(data_02101a64)` (compile-time `ds_ptr` constant from `include/ds_symbols.h`).
  - Stride arithmetic: `ds_ptr mgr_va = DS_ADDR(data_02101a64) + (u32)idx * 0x38u;`
- **Global scalar / pointer value**:
  - `extern s32 data_027e02a8; data_027e02a8 |= 0x200;` -> `DS_GLOBAL(s32, data_027e02a8) |= 0x200;`
  - `extern s32 *data_027e038c;` -> `s32 *dst = DS_PTR(s32, DS_GLOBAL(ds_ptr, data_027e038c));`
- **Null checks on `ds_ptr`**: `if (va != 0u)` (NOT `NULL`).
- **Local stack buffer/struct passed by `ds_ptr` to another DS function**:
  ```c
  ds_ptr sp_mark = ds_stack_mark();
  ds_ptr buf_va  = ds_stack_alloc(64u);
  G3X_GetClipMtx(buf_va);
  MTX_Copy44To43_(buf_va, dst_va);
  ds_stack_restore(sp_mark); /* restore before every return! */
  ```

### Pattern 4 — Hardware MMIO (`0x0400xxxx`) & Math Coprocessor
Replace direct volatile pointer dereferences (and `M2C_FIELD((void *)0x0400xxxx, ...)`) with `ds_mmio.h` macros:
- **Reads**: `DS_MMIO_R8(addr)`, `DS_MMIO_R16(addr)`, `DS_MMIO_R32(addr)`, `DS_MMIO_R64(addr)`
- **Writes**: `DS_MMIO_W8(addr, v)`, `DS_MMIO_W16(addr, v)`, `DS_MMIO_W32(addr, v)`, `DS_MMIO_W64(addr, v)`
- **Read-modify-write**:
  `*(u16 *)0x04000304 |= 0x8000;` -> `DS_MMIO_W16(DS_REG_POWCNT1, DS_MMIO_R16(DS_REG_POWCNT1) | 0x8000u);`
- **DIV / SQRT**: Either keep exact register sequences with `DS_MMIO_W16/W64/R32/R64` (`DS_REG_DIVCNT`, `DS_REG_DIV_NUMER`, `DS_REG_DIV_DENOM`, `DS_REG_DIV_RESULT`, `DS_REG_SQRTCNT`, `DS_REG_SQRT_PARAM`, `DS_REG_SQRT_RESULT`) — backed by bit-exact hardware emulation in `ds_runtime.c` — or use `ds_hw_div32(n, d)`, `ds_hw_rem32(n, d)`, `ds_hw_div64(n, d)`, `ds_hw_rem64(n, d)`, `ds_hw_sqrt32(x)`, `ds_hw_sqrt64(x)`.

### Pattern 5 — Decl-Only C++ Virtual Calls (`unknownXX`) & Function Pointers
- Replace decl-only C++ class vtable calls (`mgr->unknown08(self)` at vtable slot byte offset `0x08`) with `DS_VCALL`:
  ```c
  DS_VCALL(mgr_va, 0x08u, void (*)(ds_ptr, ds_ptr), mgr_va, self_va);
  ```
- Note: slot `N` (0-indexed in class declaration) is at byte offset `N * 4` (`slot 0 = 0x00`, `slot 2 = 0x08`, `slot 9 = 0x24`, `slot 12 = 0x30`). Always pass the receiver `ds_ptr` as the first argument (`this`).
- For direct 32-bit function pointer calls (not via vtable at +0):
  - With args: `DS_ICALL(fn_va, s32 (*)(ds_ptr, s32), arg0, arg1)`
  - Zero args: `DS_ICALL0(fn_va, void (*)(void))`
- Once virtual calls and C++ `struct Foo { ... };` (converted to `typedef struct Foo { ... } Foo;`) are lowered, remove `extern "C"` so the file compiles as clean C11 (`src/game/func_XXXXXXXX.c`).

### Pattern 6 — Local Struct Tags in C11
- C++ allows `struct Vec { s32 x, y, z; }; Vec v;`. In C11, always write `typedef struct Vec { s32 x, y, z; } Vec;`.

---

## Output Summary (When Batch Finishes)
Print only:
- Batch dir
- `PASSED`: list of functions that passed `tools/check_unit.py`
- `BLOCKED`: list of functions written to `BLOCKED.txt` (with 1-line error each)
