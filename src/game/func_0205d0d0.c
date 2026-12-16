/* Converted from lsw2-cpp (func_0205d0d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 game_input_is_just_pressed(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_r2;

    var_r2 = arg2;
    if (var_r2 == 4) {
        var_r2 = (s32) DS_FIELD_R(u8, arg0, 0x2A);
    }
    if (DS_FIELD_R(u16, ((var_r2 * 0xA) + arg0), 4) & (u16) arg1) {
        return 1;
    }
    return 0;
}
