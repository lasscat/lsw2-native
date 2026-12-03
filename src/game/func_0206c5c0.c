/* Converted from lsw2-cpp (func_0206c5c0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 func_0206c5c0(ds_ptr arg0) {
    u32 temp_r0;
    ds_ptr temp_r1;

    DS_FIELD_W(s32, arg0, 0x60, 6);
    DS_FIELD_W(u16, arg0, 0x880, (u16) ((DS_FIELD_R(u16, arg0, 0x880) & ~1) | 1));
    DS_FIELD_W(s32, arg0, 0x5C, 2);
    if (DS_FIELD_R(s32, arg0, 0x40) != 0) {
        func_020cf27c(DS_FIELD_R(s32, arg0, 0x40), func_02053b14(arg0 + 0x54), 0x800);
    }
    temp_r1 = arg0 + (DS_FIELD_R(s32, arg0, 0x54) << 5);
    if ((DS_FIELD_R(u16, temp_r1, 0x18) == 0) && (DS_FIELD_R(u16, temp_r1, 0x1A) == 0) &&
        (DS_FIELD_R(u16, temp_r1, 0x1C) == 0)) {

    } else {
        DS_FIELD_W(s32, arg0, 0x60, 7);
    }
    temp_r0 = (u32) (DS_FIELD_R(u16, arg0, 0x880) << 0x1A) >> 0x1F;
    if (temp_r0 == 0) {
        return temp_r0;
    }
    func_0206adbc(DS_FIELD_R(s32, DS_ADDR(data_02106d90), 0xAD4));
    DS_FIELD_W(u16, arg0, 0x880, (u16) (DS_FIELD_R(u16, arg0, 0x880) & ~0x20));
    return (u32) (arg0 + 0x800);
}
