/* Converted from lsw2-cpp (func_02065980) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02065980(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_r4;
    ds_ptr var_r1;
    u8 var_r0;

    var_r4 = 1;
    var_r1 = func_020658e4((ds_ptr) arg0, (ds_ptr) arg1, arg2);
    var_r0 = DS_FIELD_R(u8, var_r1, 0);
    if (var_r0 != 0u) {
        do {
            if (var_r0 == 0xAu) {
                var_r1 += 1u;
            }
            if (DS_FIELD_R(u8, var_r1, 0) == 0x20u) {
                do {
                    var_r1 += 1u;
                } while (DS_FIELD_R(u8, var_r1, 0) == 0x20u);
            }
            var_r4 += 1;
            var_r1 = func_020658e4((ds_ptr) arg0, var_r1, arg2);
            var_r0 = DS_FIELD_R(u8, var_r1, 0);
        } while (var_r0 != 0u);
    }
    return var_r4;
}
