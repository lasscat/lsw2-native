/* Converted from lsw2-cpp (func_02029120) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02029120(s32 a0, u16 a1) {
    u16 v = a1;
    if (a0 == 0) {
        return;
    }
    if (DS_FIELD_R(u16, (ds_ptr)a0, 0xca) != v) {
        DS_FIELD_W(u16, (ds_ptr)a0, 0xca, v);
        DS_FIELD_W(u8, (ds_ptr)a0, 0xd0, 1);
    }
    DS_FIELD_W(u16, (ds_ptr)a0, 0x6b4, v);
}
