/* Converted from lsw2-cpp (func_020832b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u8 func_020832b0(s32 arg0, s32 arg1) {
    s32 temp_r1;
    ds_ptr temp_r2;

    temp_r2 = (u32)arg0 + ((u32)arg1 << 2);
    temp_r1 = DS_FIELD_R(s32, temp_r2, 0xEC);
    if (temp_r1 == -1) {
        return 0xFAU;
    }
    return DS_FIELD_R(u8, (ds_ptr)DS_FIELD_R(s32, temp_r2, 0x134), (u32)temp_r1);
}
