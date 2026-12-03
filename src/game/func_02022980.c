/* Converted from lsw2-cpp (func_02022980) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02022980(ds_ptr arg0) {
    if (DS_FIELD_R(u16, arg0, 0x212) != 0x54) {
        return;
    }
    DS_FIELD_W(s32, arg0, 0x84, 0x13);
    DS_FIELD_W(ds_ptr, arg0, 0x10, DS_ADDR(func_02022bbc));
    DS_FIELD_W(s32, arg0, 8, (s32) (DS_FIELD_R(s32, arg0, 8) | 0x200));
}
