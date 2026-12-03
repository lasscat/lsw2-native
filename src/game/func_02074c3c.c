/* Converted from lsw2-cpp (func_02074c3c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02074c3c(ds_ptr a0, ds_ptr a1, s32 a2) {
    DS_FIELD_W(u8, a0, 0x0, 0);
    DS_FIELD_W(s32, a0, 0x10, 0);
    DS_FIELD_W(s32, a0, 0x14, a1[0]);
    DS_FIELD_W(s32, a0, 0x18, a1[1]);
    DS_FIELD_W(s32, a0, 0x1c, a1[2]);
    DS_FIELD_W(s32, a0, 0x20, *(s32 *) &a2);
    DS_FIELD_W(s32, a0, 0x24, 0);
    DS_FIELD_W(s32, a0, 0x28, 0);
}
