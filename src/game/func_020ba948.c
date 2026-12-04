/* Converted from lsw2-cpp (func_020ba948) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020ba948(s32 arg0) {
    ds_ptr var_r4;
    s32 var_r3;
    u8 temp_r2;

    if (arg0 == 0xFFFF) {
        return;
    }
    var_r4 = DS_ADDR(data_0210e0b4);
    var_r3 = 0x1F;
loop_3:
    if (DS_FIELD_R(u16, var_r4, 0) == arg0) {
        temp_r2 = DS_FIELD_R(u8, var_r4, 2);
        if (temp_r2 != 0xFF) {
            func_020ba9b0((ds_ptr)((u32)temp_r2 * 0x1CU + (u32)DS_ADDR(data_0210dd98)));
            DS_FIELD_W(u8, var_r4, 2, 0xFFU);
            return;
        }
    }
    var_r4 = (ds_ptr)((u32)var_r4 - 4U);
    var_r3 -= 1;
    if (var_r3 < 0) {
        return;
    }
    goto loop_3;
}
