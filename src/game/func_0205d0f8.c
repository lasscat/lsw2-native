/* Converted from lsw2-cpp (func_0205d0f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 game_input_is_any_just_pressed(s32 arg0, s32 arg1) {
    u8 var_ip;
    u8 var_lr;

    var_ip = 0;
loop_1:
    var_lr = var_ip;
    if (var_ip == 4) {
        var_lr = DS_FIELD_R(u8, arg0, 0x2A);
    }
    if (DS_FIELD_R(u16, ((var_lr * 0xA) + arg0), 4) & (u16) arg1) {
        return 1;
    }
    var_ip += 1;
    if ((u32) var_ip >= 4U) {
        return 0;
    }
    goto loop_1;
}
