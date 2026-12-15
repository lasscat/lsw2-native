/* Converted from lsw2-cpp (func_0206316c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 game_save_read_slot_checked(s32 arg0) {
    s32 var_r0;

    func_02063074(arg0);
    if (game_save_read_slot(arg0) != 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        return var_r0;
    }
    if (func_02063510(DS_FIELD_R(s32, DS_ADDR(data_02104364), 0x20), 0xA0) == 0) {
        return 1;
    }
    return 0;
}
