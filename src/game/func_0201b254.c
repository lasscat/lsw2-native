/* Converted from lsw2-cpp (func_0201b254) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201b254(ds_ptr arg0, s32 arg1) {
    DS_FIELD_W(s32, arg0, 0x14, (s32) ((DS_FIELD_R(s32, arg0, 0x14) & ~0xC00) | ((u32) (arg1 << 0x1E) >> 0x14)));
}
