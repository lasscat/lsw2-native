/* Converted from lsw2-cpp (func_0205d8bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205d8bc(ds_ptr arg0, s32 arg1, s32 arg2) {
    s32 var_r2;

    var_r2 = DS_FIELD_R(s32, arg0, 8);
    if (var_r2 != 0) {
        var_r2 -= 4;
    }
    DS_VCALL(arg0, 0x38, s32(*)(ds_ptr, s32, s32, s32), arg0, arg1, var_r2, arg2);
}
