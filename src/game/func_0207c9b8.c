/* Converted from lsw2-cpp (func_0207c9b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207c9b8(s32 arg0) {
    func_0205e8d0(arg0 + 0xa4);
    func_0200fa74((ds_ptr)((u32)DS_ADDR(data_021019f4) + (u32)DS_GLOBAL(s32, data_027e02a4) * 0x38U));
    if (DS_GLOBAL(s32, data_027e02a4) == 0) {
        DS_GLOBAL(s32, data_027e02a4) = 1;
    } else {
        DS_GLOBAL(s32, data_027e02a4) = 0;
    }
    func_0200fa74((ds_ptr)((u32)DS_ADDR(data_021019f4) + (u32)DS_GLOBAL(s32, data_027e02a4) * 0x38U));
    if (DS_GLOBAL(s32, data_027e02a4) == 0) {
        DS_GLOBAL(s32, data_027e02a4) = 1;
    } else {
        DS_GLOBAL(s32, data_027e02a4) = 0;
    }
    func_0200171c(0);
    func_020ac278(DS_ADDR(data_027e0874), 4, 0);
}
