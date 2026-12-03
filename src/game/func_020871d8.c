/* Converted from lsw2-cpp (func_020871d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020871d8(ds_ptr arg0, s8 arg1) {
    if (DS_FIELD_R(u8, arg0, 0x2BB6) == 0) {
        DS_FIELD_W(s8, arg0, 0x4560, arg1);
    }
}
