/* Converted from lsw2-cpp (func_02016bbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02016bbc(ds_ptr arg0) {
    if (DS_FIELD_R(u16, arg0, 0x212) == 0xA1) {
        DS_FIELD_W(s8, arg0, 0x214, 0x19);
        DS_FIELD_W(s8, arg0, 0x1C0, 1);
        return;
    }
    DS_FIELD_W(s8, arg0, 0x1D8, (s8) (DS_FIELD_R(s8, arg0, 0x1D8) + 1));
}
