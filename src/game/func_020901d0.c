/* Converted from lsw2-cpp (func_020901d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020901d0(ds_ptr arg0) {
    s32 temp_r1;
    s32 temp_r2;
    s32 var_r3;
    u32 var_r2;

    var_r3 = 0;
    var_r2 = 0;
    do {
        temp_r1 = ((s32 *) arg0)[var_r2 + 0xF6];
        var_r2 += 1;
        var_r3 |= temp_r1;
    } while (var_r2 < 4U);
    DS_FIELD_W(s8, arg0, 0x478, 0);
    temp_r2                      = var_r3 | DS_FIELD_R(s32, arg0, 0x3D0);
    temp_r2 &= ~DS_FIELD_R(s32, arg0, 0x3D4);
    if (temp_r2 == DS_FIELD_R(s32, arg0, 0x3CC)) {
        return;
    }
    DS_FIELD_W(s32, arg0, 0x3CC, temp_r2);
    func_02090228();
}
