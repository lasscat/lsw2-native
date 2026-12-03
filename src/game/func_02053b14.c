/* Converted from lsw2-cpp (func_02053b14) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02053b14(ds_ptr arg0_va) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    s32 var_r4;

    if (DS_GLOBAL(s32, data_027e02a8) & 0x200) {
        var_r4 = 0;
    } else {
        var_r4 = *arg0;
    }
    return (var_r4 << 0x15) + 0x06000000 + (((u32) (*func_020531d8() << 0x13) >> 0x1B) << 0xB);
}
