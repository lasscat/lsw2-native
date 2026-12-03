/* Converted from lsw2-cpp (func_0202d7f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0202d7f8(ds_ptr arg0, s32 arg1, ds_ptr arg2, s32 arg3) {
    if (DS_FIELD_R(u16, arg0, 0xC) == 1) {
        if (DS_FIELD_R(u16, arg2, 0xC) == 1) {
            return 0;
        }
        if ((u32) (arg3 - 8) <= 1U) {
            return 1;
        }
        return func_02095eb8(DS_ADDR(data_0210786c), arg1, arg3);
    }
    if ((u32) (arg1 - 8) <= 1U) {
        if (DS_FIELD_R(u16, arg2, 0xC) == 1) {
            return 1;
        }
    } else if (func_02095eb8(DS_ADDR(data_0210786c), arg1, arg3) != 0) {
        return 1;
    }
    return 0;
}
