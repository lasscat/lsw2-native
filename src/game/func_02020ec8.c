/* Converted from lsw2-cpp (func_02020ec8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02020ec8(ds_ptr arg0) {
    DS_FIELD_W(s8, arg0, 0x1BC, 2);
    if (DS_FIELD_R(u16, arg0, 0x212) != 0x13F) {
        return;
    }
    DS_FIELD_W(s32, arg0, 8, (s32) (DS_FIELD_R(s32, arg0, 8) & ~1));
    func_02001990(arg0, 0);
}
