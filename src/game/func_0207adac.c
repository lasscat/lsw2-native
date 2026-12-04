/* Converted from lsw2-cpp (func_0207adac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0207adac(ds_ptr arg0) {
    s32 i;
    ds_ptr temp_r2;
    s32 field_44;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ff050));
    func_020660c0(DS_FIELD_R(s32, arg0, 0x18), 2, 4, 0x5A, 0);
    func_020536a8(DS_FIELD_R(s32, arg0, 0x14), 0);
    i = 0;
    do {
        temp_r2 = DS_FIELD_R(ds_ptr, arg0 + (u32)i * 4u, 0x1C);
        DS_FIELD_W(s32, temp_r2, 8, (s32)(DS_FIELD_R(s32, temp_r2, 8) | 2));
        DS_FIELD_W(s32, arg0 + (u32)i * 4u, 0x1C, 0);
        i++;
    } while (i < 5);
    field_44 = DS_FIELD_R(s32, arg0, 0x44);
    if (field_44 != 0) {
        func_0205e860(field_44);
    }
    DS_FIELD_W(s32, arg0, 0x44, 0);
    func_0205365c(DS_FIELD_R(s32, arg0, 0x14), 0);
    func_02067bd0(arg0 + 0xCu);
    return arg0;
}
