/* Converted from lsw2-cpp (func_02054db8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02054db8(ds_ptr arg0_va) {
    u16 *arg0 = (arg0_va != 0u) ? DS_PTR(u16, arg0_va) : NULL;
    u32 temp_r0;

    if (arg0 == NULL) {
        return 0;
    }
    temp_r0 = (u32) (*arg0 << 0x1E) >> 0x1E;
    switch (temp_r0) {                              /* irregular */
        case 0:
            return 0;
        case 1:
            return 0x200;
        case 2:
            return 0x20;
        default:
            return 0;
    }
}
