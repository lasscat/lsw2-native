/* Converted from lsw2-cpp (func_0201aaf4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201aaf4(s32 arg0, s32 arg1, ds_ptr arg2) {
    DS_FIELD_W(u8, arg2, 0, DS_FIELD_R(u8, DS_ADDR(data_027e01fc), ((u32)arg0 << 4) + ((u32)arg1 << 2)));
    DS_FIELD_W(u8, arg2, 1, DS_FIELD_R(u8, DS_ADDR(data_027e01fd), ((u32)arg0 << 4) + ((u32)arg1 << 2)));
}
