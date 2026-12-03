/* Converted from lsw2-cpp (func_0208af20) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208af20(ds_ptr arg0) {
    u8 sp[3];
    u8 v;
    u8 flag;
    u16 temp_r2;
    u16 var_r1;
    ds_ptr temp_r0;

    sp[0]   = DS_FIELD_R(u8, DS_ADDR(data_020f0278), 0);
    sp[1]   = DS_FIELD_R(u8, DS_ADDR(data_020f0278), 1);
    sp[2]   = DS_FIELD_R(u8, DS_ADDR(data_020f0278), 2);
    temp_r0 = (ds_ptr) func_02053b14(arg0 + 8u);
    flag    = DS_FIELD_R(u8, DS_ADDR(data_0210930c), 0x19A);
    v       = sp[flag];
    if (flag == 1) {
        var_r1 = v | 0x4000;
    } else {
        var_r1 = v | 0x3000;
    }
    temp_r2                                  = var_r1 + (DS_FIELD_R(u8, arg0, 0x80) * 2);
    DS_FIELD_W(u16, temp_r0, 0x4C, temp_r2);
    DS_FIELD_W(s16, temp_r0, 0x4E, (s16) (temp_r2 + 1));
    DS_FIELD_W(s16, temp_r0, 0x8C, (s16) (temp_r2 + 0x20));
    DS_FIELD_W(s16, temp_r0, 0x8E, (s16) (temp_r2 + 0x21));
}
