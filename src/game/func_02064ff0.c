/* Converted from lsw2-cpp (func_02064ff0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02064ff0(ds_ptr arg0, ds_ptr arg1) {
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r5;
    s32 var_ip;

    if (arg1 != NULL) {
        temp_r4 = func_020c3c48(arg1);
        temp_r5 = func_020c3c54(arg1);
        temp_r3 = func_020c3d2c(arg1);
        if (DS_FIELD_R(u16, arg1, 0x20) & 0x8000) {
            var_ip = 1;
        } else {
            var_ip = 0;
        }
        if (func_02065078(arg0, temp_r4, temp_r5, temp_r3, var_ip) != 0) {
            func_020c3c60(arg1, DS_FIELD_R(s32, arg0, 0), DS_FIELD_R(s32, arg0, 4));
            func_020c3d38(arg1, DS_FIELD_R(s32, arg0, 8));
        }
        return 1;
    }
    return 0;
}
