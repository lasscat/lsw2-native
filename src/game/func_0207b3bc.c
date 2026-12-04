/* Converted from lsw2-cpp (func_0207b3bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207b3bc(ds_ptr arg0, s32 arg1) {
    s32 var_r4;
    u8 temp_r0;

    if (func_0207b33c(arg0) == 0) {
        return;
    }
    temp_r0 = DS_FIELD_R(u8, arg0, 0x6C4);
    var_r4  = 0;
    if (!(temp_r0 & 2)) {
        var_r4 = 1;
    }
    if (temp_r0 & 4) {
        var_r4 = 1;
    }
    func_02004404(arg0, arg1);
    if (DS_FIELD_R(u8, arg0, 0x6C4) & 4) {
        var_r4 = 1;
    }
    if (var_r4 != 0) {
        func_02004b00(arg0);
    }
    func_020045c8(arg0);
}
