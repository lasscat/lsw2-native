/* Converted from lsw2-cpp (func_0201270c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201270c(ds_ptr arg0) {
    if (DS_FIELD_R(ds_ptr, arg0, 0x1C4) == NULL) {
        return;
    }
    if (DS_FIELD_R(u8, arg0, 0x214) == 1) {
        DS_FIELD_W(u16, arg0, 0x14E, (u16) (DS_FIELD_R(u16, arg0, 0x14E) & ~1));
    }
    DS_FIELD_W(s8, DS_FIELD_R(ds_ptr, arg0, 0x1C4), 0x39C, 0);
}
