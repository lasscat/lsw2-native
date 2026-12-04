/* Converted from lsw2-cpp (func_02026318) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02026318(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0x1BC) == 1) {
        DS_FIELD_W(u8, arg0, 0x1BC, 0U);
        DS_FIELD_R(s32, arg0, 8) |= 1;
        DS_FIELD_W(s8, arg0, 0x217, 1);
    } else {
        DS_FIELD_W(u8, arg0, 0x1BC, 1U);
        DS_FIELD_R(s32, arg0, 8) &= ~1;
        DS_FIELD_W(s8, arg0, 0x217, 0);
    }
    func_020261fc(arg0);
}
