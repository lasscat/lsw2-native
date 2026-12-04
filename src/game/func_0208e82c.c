/* Converted from lsw2-cpp (func_0208e82c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208e82c(ds_ptr arg0, s32 arg1, s32 arg2) {
    ds_ptr temp_r1;

    if (arg1 == 0) {
        if ((u32) (DS_FIELD_R(s32, arg0, 0xEC) - 4) > 1U) {
            return;
        }
        if (arg2 == 1) {
            DS_FIELD_W(s8, arg0, 0xE3, 1);
        }
        func_0208e874(arg0, 1);
        return;
    }
    temp_r1                      = DS_FIELD_R(ds_ptr, arg0, 0x30);
    DS_FIELD_W(s32, temp_r1, 8, (s32) (DS_FIELD_R(s32, temp_r1, 8) & ~1));
}
