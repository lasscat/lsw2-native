# Architecture — `lsw2-native`

## 1. Goal & Non-Negotiable Rule

Build a **100% pure native C11/C++17 binary** for *LEGO Star Wars II* (NDS USA) that compiles directly with host `clang` (arm64 / x86_64) and passes 100% logic parity against melonDS (`../lsw2port/tools/parity.py`).

- **No ARM-to-C static lifting** (`arm2c` / `build/lift/`) in the final `lsw2-native` executable. (During M1/M5 bring-up only, per-function differential tests may compare native C functions against reference execution in a separate test harness.)
- **Game logic must never be altered**, only lowered from 32-bit NDS C/C++ idioms to portable 64-bit-safe native C/C++.

---

## 2. Why Naive 64-bit Compilation of `../lsw2-cpp/src/auto/` Fails

Scanning the `3,671` available ARM9 game sources (`head` + `branch` + `job`, plus SDK files in `../lsw2-cpp/src/auto/`) shows 5 concrete portability hazards:

1. **LP64 `long` width mismatch (`include/m2c.h`)**
   - `m2c.h` defines `typedef long s32; typedef unsigned long u32;`. On 64-bit macOS/Linux (LP64), `long` is **64-bit**, breaking 32-bit overflow, shifts, and struct sizes.
   - Fix: `<stdint.h>` exact-width types (`int32_t`, `uint32_t`).

2. **32-bit pointer casts & 4-byte struct/vtable layouts**
   - Game structs, linked lists, save buffers, and `237,956 B` of ROM `.data`/`.rodata` embed 32-bit NDS addresses (`0x02xxxxxx`, `0x01ffxxxx`) and cast freely between pointers and `u32`/`s32` (e.g. `(Manager *)((s32)&data_02101a64 + idx * 0x38)`).
   - Making `void *` 8 bytes on arm64/x86_64 corrupts every struct offset, array stride, and ROM data pointer.

3. **Raw byte-offset struct access (`1,892` game files using `M2C_FIELD`)**
   - Over 1,890 game files access fields via `M2C_FIELD(base, type *, offset)` (`*(type *)((s8 *)base + offset)`), which relies on exact 32-bit NDS byte offsets inside RAM and ROM structs.

4. **Direct NDS MMIO dereferences (`235` game files)**
   - Functions directly read/write `0x0400xxxx` hardware addresses (`vu32 *` / `vu16 *` for hardware DIV/SQRT, GX 3D matrix/geometry FIFO, PPU BG/OBJ/palette/VRAM, DMA, IME, KEYINPUT).

5. **Decl-only C++ vtable classes (`369` `.cpp` game files)**
   - `.cpp` files define classes with `virtual void unknown00(); ...` whose actual vtable pointers live inside `src/data/*.c` as raw 32-bit NDS function addresses (`func_02xxxxxx`), plus un-consolidated per-TU `extern` prototypes across `4,574` standalone files.

---

## 3. Phase 1 Architecture: 32-bit NDS Virtual Arena + Native C Functions

Instead of rewriting 3,691 functions into 64-bit pointers before the game can even boot, Phase 1 uses a **32-bit NDS Virtual Arena (`ds_ptr` = `uint32_t`)** inside a standard 64-bit native executable:

```
  All 3,691 Game Functions (src/game/*.c, compiled natively by clang)
           │
           ├──► Memory & Structs ──► 32-bit Virtual Arena (g_ds_mem: ITCM + 4 MB RAM + DTCM)
           │                         All pointers inside DS structs/globals stay ds_ptr (uint32_t)
           │                         DS_FIELD / DS_REF keeps every byte offset 100% intact
           │
           ├──► Virtual & Indirect Calls ──► ds_fn_table[] (generated from symbols.txt)
           │                                 Maps 0x02xxxxxx / 0x01ffxxxx -> native C fn ptr
           │
           ├──► Hardware MMIO (0x0400xxxx) ─► ds_mmio.h -> native DIV/SQRT + nitro-pc PPU/GX/SND
           │
           └──► NitroSDK / BIOS SWIs ───────► src/hle/ (native C SDK + 18 SWI implementations)
                                                      │
                                                      ▼
                                        src/platform/ (SDL3 window/audio/saves + Headless)
```

### Why this is the best design (especially with DeepSeek swarms)
1. **Zero struct-layout guesswork**: Every `M2C_FIELD` offset, `src/data/` pointer, ROM table, and save structure works identically on day 1.
2. **Mechanical, local, parallelizable**: Lowering `M2C_FIELD`, `(u32)ptr`, `0x0400xxxx`, and `mgr->unknown08(...)` to `DS_*` macros requires **only single-file context** (`src/game/func_XXXXXXXX.c`), which means a Python pre-converter handles ~80% automatically and a swarm of smaller/cheaper agents (DeepSeek) can cleanly finish the rest without breaking other files.
3. **Direct melonDS parity**: Because `g_ds_mem` matches the exact 4 MB Main RAM + ITCM + DTCM layout of a DS, `../lsw2port/tools/parity.py` can compare `g_ds_mem` byte-for-byte against melonDS at every frame checkpoint across all 74 levels!
4. **Pure native execution**: Every instruction executed for game logic is host machine code compiled from C/C++ by `clang`, with full source debugging, sanitizers (`ASan`/`UBSan`), profiling, and native enhancements (60 fps, widescreen, Metal/SDL_GPU 3D).

---

## 4. Phase 2 Evolution (Optional Post-Parity Cleanup — M8)

Once `lsw2-native` boots and passes 74-level melonDS parity as a 100% pure native binary:
- Gradually recover canonical struct headers (`Vec3`, `Entity`, `PlayerState`, `Camera`, `Scene`) in `include/game_types.h`.
- Replace `DS_FIELD_*` macros and anonymous `func_XXXXXXXX` names subsystem-by-subsystem while keeping parity green on every commit.
