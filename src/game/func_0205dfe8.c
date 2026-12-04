/* Converted from lsw2-cpp (func_0205dfe8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205dfe8(ds_ptr arg0) {
    s32 i;

    DS_FIELD_W(s32, arg0, 0x18, 0);
    DS_FIELD_W(s16, arg0, 0x1C, 0);
    DS_FIELD_W(s16, arg0, 0x1E, 0);
    DS_FIELD_W(s8, arg0, 0x22, 0);
    for (i = 0; i < 5; i++) {
        DS_FIELD_W(s32, arg0, ((u32)(i + 1) << 2), 0);
    }
}
