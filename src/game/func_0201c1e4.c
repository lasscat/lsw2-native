/* Converted from lsw2-cpp (func_0201c1e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201c1e4(ds_ptr arg0, s32 arg1, s32 arg2) {
    DS_FIELD_W(s32, arg0, 0x4C, (s32) (arg1 << 0xC));
    DS_FIELD_W(s32, arg0, 0x50, (s32) (arg2 << 0xC));
}
