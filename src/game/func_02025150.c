/* Converted from lsw2-cpp (func_02025150) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02025150(ds_ptr arg0) {
    if (DS_FIELD_R(u16, arg0, 0x212) == 0x2B) {
        DS_FIELD_W(s8, arg0, 0x232, 1);
    }
}
