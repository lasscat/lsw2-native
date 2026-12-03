/* Converted from lsw2-cpp (func_020ab614) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ab614(ds_ptr arg0, ds_ptr arg1) {
    s32 res;

    if (DS_FIELD_R(u16, arg0, 0x14) & 1) {
        DS_FIELD_R(u16, arg0, 0x14) &= ~3;
    }
    res                         = func_020abeac(DS_ADDR(data_0210a0b4), DS_FIELD_R(ds_ptr, arg1, 0));
    DS_FIELD_W(ds_ptr, arg1, 0, NULL);
    return res;
}
