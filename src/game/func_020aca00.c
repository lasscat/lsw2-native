/* Converted from lsw2-cpp (func_020aca00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020aca00(ds_ptr arg0, s32 arg1) {
    u16 temp_r3;
    ds_ptr temp_ip;

    DS_FIELD_W(s32, arg0, 0x48, arg1);
    if (arg1 == 0xD) {
        DS_FIELD_W(s8, arg0, 0x40, 0);
        G3X_SetFog(0, 0, DS_FIELD_R(u16, arg0, 0x44), DS_FIELD_R(u16, arg0, 0x46));
        return;
    }
    temp_ip                      = DS_PTR(u32, DS_ADDR(data_020ffbe8))[arg1];
    DS_FIELD_W(u16, arg0, 0x46, (u16) DS_FIELD_R(s32, temp_ip, 4));
    DS_FIELD_W(u16, arg0, 0x44, (u16) DS_FIELD_R(s32, temp_ip, 8));
    temp_r3                      = DS_FIELD_R(u16, temp_ip, 2);
    DS_FIELD_W(u16, arg0, 0x42, temp_r3);
    DS_MMIO_W32(0x04000358u, temp_r3 | 0x1F0000);
    DS_FIELD_W(s8, arg0, 0x40, 1);
    G3X_SetFog(1, 0, DS_FIELD_R(u16, arg0, 0x44), DS_FIELD_R(u16, arg0, 0x46));
}
