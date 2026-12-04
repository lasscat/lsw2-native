/* Converted from lsw2-cpp (func_0201faf8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201faf8(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0x1BC) == 1) {
        return;
    }
    DS_FIELD_W(u8, arg0, 0x1BC, 4U);
    DS_FIELD_W(s32, arg0, 0x194, *DS_PTR(s32, DS_ADDR(data_020f03b4) + (DS_FIELD_R(u16, arg0, 0x212) * 0x10)));
    DS_FIELD_W(u16, arg0, 0x14E, (u16) ((DS_FIELD_R(u16, arg0, 0x14E) & ~1) | 1));
    DS_FIELD_W(u16, arg0, 0x14E, (u16) (DS_FIELD_R(u16, arg0, 0x14E) & ~2));
    DS_VCALL(arg0, 0x24, s32(*)(ds_ptr, s32, s32, s32, s32), arg0, 0x56, 0, 1, 1);
}
