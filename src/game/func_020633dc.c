/* Converted from lsw2-cpp (func_020633dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s8 func_020633dc(s32 arg0) {
    s8 var_r4;

    var_r4 = 0;
    if (func_02063510(DS_FIELD_R(s32, DS_ADDR(data_02104364), 0x20), 0xA0) == 0) {
        var_r4 = 1;
    }
    DS_FIELD_W(u8, DS_ADDR(data_021043ac), arg0, var_r4);
    return var_r4;
}
