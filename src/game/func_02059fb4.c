/* Converted from lsw2-cpp (func_02059fb4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02059fb4(ds_ptr arg0, s16 arg1, s16 arg2, s32 arg3) {
    s32 temp_r0;

    DS_FIELD_W(s32, arg0, 0, 0);
    DS_FIELD_W(s16, arg0, 4, arg1);
    DS_FIELD_W(s16, arg0, 6, arg2);
    DS_FIELD_W(s8, arg0, 8, 0);
    DS_FIELD_W(s8, arg0, 9, 0);
    DS_FIELD_W(s32, arg0, 0xC, arg3);
    if ((arg3 != 2) && (arg3 != 3) && (arg3 != 4)) {
        DS_FIELD_W(s32, arg0, 0xC, 4);
    }
    temp_r0                   = func_0205a348(arg0);
    DS_FIELD_W(s32, arg0, 0, func_0205e818((temp_r0 * 2) - temp_r0, 3, 4));
    func_0205a868(arg0);
    return arg0;
}
