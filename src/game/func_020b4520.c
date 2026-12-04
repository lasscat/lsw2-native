/* Converted from lsw2-cpp (func_020b4520) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b4520(s32 arg0, u32 arg1) {
    u32 var_r1;
    ds_ptr temp_r3;

    var_r1  = arg1;
    temp_r3 = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210dafc), (u32)arg0 * 4);
    if (temp_r3 == 0) {
        return;
    }
    DS_GLOBAL(ds_ptr, data_0210daf0) = temp_r3;
    if (var_r1 < 0x20U) {
        var_r1 = 0x20;
    } else if (var_r1 > 0xFFU) {
        var_r1 = 0xFF;
    }
    DS_FIELD_W(s8, temp_r3, 0x2B, (s8) var_r1);
    func_020b4564(arg0);
}
