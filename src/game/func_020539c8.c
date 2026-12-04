/* Converted from lsw2-cpp (func_020539c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020539c8(ds_ptr arg0_va) {
    ds_ptr arg0 = arg0_va;
    u32 idx = (u32)DS_FIELD_R(s32, arg0, 0);
    s32 t = DS_FIELD_R(s32, DS_ADDR(data_02101b78), (idx << 5) + 4u) & 7;
    if (t == 1 && DS_FIELD_R(s32, arg0, 4) >= 3) {
        goto ret1;
    }
    if (t == 2 && DS_FIELD_R(s32, arg0, 4) >= 2) {
        goto ret1;
    }
    if (t == 4 && DS_FIELD_R(s32, arg0, 4) == 2) {
        goto ret1;
    }
    goto ret0;
ret1:
    return 1;
ret0:
    return 0;
}
