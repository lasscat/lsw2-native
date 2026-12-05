/* Converted from lsw2-cpp (func_02075be0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02075be0.
 * The second parameter is passed by value (4 bytes), which is why the
 * prologue saves r0-r3 and the value is reloaded from [sp, #4].
 */
void func_02075be0(s32 a0, s32 a1) {
    ds_ptr base = (ds_ptr)a0;
    ds_ptr p    = base;
    ds_ptr e    = (ds_ptr)((u32)base + 0x100);

    do {
        DS_FIELD_W(s32, p, 0x4, 0);
        p = (ds_ptr)((u32)p + 0x8);
    } while ((u32)p < (u32)e);

    DS_FIELD_W(s32, base, 0x100, a1);
    DS_FIELD_W(s32, base, 0x104, 0);
}
