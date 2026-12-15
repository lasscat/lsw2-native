/* Converted from lsw2-cpp (func_020648e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 game_touch_read_motion_samples(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2) {
    s32 temp_lr;
    s32 temp_r5_2;
    s32 var_r3;
    u8 temp_r0;
    ds_ptr temp_ip;
    ds_ptr temp_r5;

    var_r3 = 0;
    {
        u8 idx    = DS_FIELD_R(u8, arg0, 0x55);
        temp_r5   = arg0 + (idx * 2);
        temp_r5_2 = DS_FIELD_R(u8, temp_r5, 0x4B) << 0xC;
        temp_lr   = DS_FIELD_R(u8, temp_r5, 0x4A) << 0xC;
    }
    DS_FIELD_W(s32, arg1, 0, temp_lr);
    DS_FIELD_W(s32, arg1, 4, temp_r5_2);
    DS_FIELD_W(s32, arg2, 0, temp_lr);
    DS_FIELD_W(s32, arg2, 4, temp_r5_2);
    {
        u8 b                                                 = DS_FIELD_R(u8, arg0, 0x55);
        DS_MMIO_W16(0x04000280, 0U);
        DS_MMIO_W32(0x04000280u + 0x10, (s32) (b + 4));
    }
    DS_MMIO_W32(0x04000280u + 0x18, 5);
    DS_MMIO_W32(0x04000280u + 0x1C, 0);
    do {

    } while (DS_MMIO_R16(0x04000280) & 0x8000);
    temp_ip = arg0 + (DS_MMIO_R32(0x040002A8u) * 2);
    temp_r0 = DS_FIELD_R(u8, temp_ip, 0x4A);
    if (temp_r0 != 0xFF) {
        DS_FIELD_W(s32, arg1, 0, (s32) (temp_r0 << 0xC));
        DS_FIELD_W(s32, arg1, 4, (s32) (DS_FIELD_R(u8, temp_ip, 0x4B) << 0xC));
        if ((DS_FIELD_R(s32, arg1, 0) == DS_FIELD_R(s32, arg2, 0)) &&
            (DS_FIELD_R(s32, arg1, 4) == DS_FIELD_R(s32, arg2, 4))) {

        } else {
            var_r3 = 1;
        }
    }
    return var_r3;
}
