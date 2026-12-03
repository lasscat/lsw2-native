/* Converted from lsw2-cpp (func_020240b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020240b0(ds_ptr arg0, s32 arg1) {
    func_02011384();
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fd948));
    DS_FIELD_W(s32, arg0, 0x21C, 0);
    DS_FIELD_W(s32, arg0, 0x220, 0);
    DS_FIELD_W(s8, arg0, 0x225, 0);
    DS_FIELD_W(ds_ptr, arg0, 0x10, DS_ADDR(func_02024394));
    if (arg1 == 0x188) {
        DS_FIELD_W(s32, arg0, 8, (s32) (DS_FIELD_R(s32, arg0, 8) & ~1));
    }
    return arg0;
}
