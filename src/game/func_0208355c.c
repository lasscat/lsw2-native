/* Converted from lsw2-cpp (func_0208355c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208355c(s32 arg0, ds_ptr arg1) {
    u16 temp_r2;

    temp_r2 = DS_FIELD_R(u16, arg1, 0xC);
    if (temp_r2 == 2) {
        if (func_020838b8(arg0, arg1) != 0) {
            DS_FIELD_W(s32, arg1, 0x6B0, arg0);
        }
        return;
    }
    if (temp_r2 != 4) {
        return;
    }
    temp_r2 = DS_FIELD_R(u16, arg1, 0x212);
    if ((u32) temp_r2 <= 0x4AU) {
        if ((u32) temp_r2 < 0x4AU) {
            if ((u32) temp_r2 <= 0x18U) {
                if (temp_r2 != 0x18) {
                    return;
                }
                goto block_19;
            }
            if (temp_r2 != 0x2B) {
                return;
            }
            goto block_19;
        }
        goto block_19;
    }
    if ((u32) temp_r2 <= 0xA4U) {
        if (((u32) temp_r2 < 0xA4U) && (temp_r2 != 0x85)) {
            return;
        }
        goto block_19;
    }
    if (temp_r2 != 0x115) {
        return;
    }
block_19:
    if (func_020838b8(arg0, arg1) != 0) {
        DS_FIELD_W(s32, arg1, 0x218, arg0);
    }
}
