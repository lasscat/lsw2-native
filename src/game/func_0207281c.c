/* Converted from lsw2-cpp (func_0207281c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class GameWorld to DS_VCALL */

/* Virtual slots observed in the frozen ARM: r0 = this (obj_va), arg in r1. */
typedef void (*vcall_u32_fn)(ds_ptr, u32);
typedef s32  (*vcall_ret_fn)(ds_ptr);
typedef void (*vcall_void_fn)(ds_ptr);

void func_0207281c(void) {
    ds_ptr obj;
    ds_ptr p;

    /* strb r2,[data_02104344] with r2 = 0 */
    DS_GLOBAL(u8, data_02104344) = 0;

    /* ldr r0,[data_0210b348] -> obj; vtable +0x48 slot, arg 0x4e20.
     * ARM: ldr r2,[r0] (vtable from [obj,#0]); ldr r2,[r2,#72]; blx r2. */
    obj = DS_GLOBAL(ds_ptr, data_0210b348);
    DS_VCALL(obj, 0x48u, void (*)(ds_ptr, u32), obj, 0x4e20u);

    /* Same obj; vtable +0x30 slot, arg 0x400141. */
    DS_VCALL(obj, 0x30u, void (*)(ds_ptr, u32), obj, 0x400141u);

    /* vtable +0 slot polled; loop calls func_02072cd0 while result is 0.
     * ARM reloads the object global (and the vtable slot) on each test. */
    while (DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 0u, s32 (*)(ds_ptr),
                    DS_GLOBAL(ds_ptr, data_0210b348)) == 0) {
        func_02072cd0();
    }

    /* vtable +0x3c slot, only this passed. */
    obj = DS_GLOBAL(ds_ptr, data_0210b348);
    DS_VCALL(obj, 0x3cu, void (*)(ds_ptr), obj);

    /* func_0205e80c returns a ds_ptr in r0; func_020af214 takes/returns ds_ptr. */
    p = func_0205e80c(0x704u, 3u, 4);
    if (p != 0u) {
        p = func_020af214(p);
    }
    DS_GLOBAL(ds_ptr, data_021092f4) = p;

    /* strb 0 at data_02104d20+0x13; strh 0 at data_02104d20+0xc. */
    DS_FIELD_W(u8, DS_ADDR(data_02104d20), 0x13, 0);
    DS_FIELD_W(u16, DS_ADDR(data_02104d20), 0xc, 0);
}
