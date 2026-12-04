/* Converted from lsw2-cpp (func_02095f28) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02095f28(s32 arg0) {
    s32 i;
    DS_FIELD_W(s32, arg0, 0, func_0205e818(14, 3, 4));
    for (i = 0; i < 14; i++) {
        DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, arg0, 0), i, 0xFF);
    }
    DS_FIELD_W(s32, arg0, 0x304, 0);
}
