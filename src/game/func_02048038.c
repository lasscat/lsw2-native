/* Converted from lsw2-cpp (func_02048038) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02048038(ds_ptr arg0) {
    if (!(DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 4), 0x5CE) & 0x800) && (DS_FIELD_R(u8, arg0, 0xE) == 0)) {
        DS_FIELD_W(u8, arg0, 0xC, (u8) (DS_FIELD_R(u8, arg0, 0xC) | 1));
        return;
    }
}
