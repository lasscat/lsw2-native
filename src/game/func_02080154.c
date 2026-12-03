/* Converted from lsw2-cpp (func_02080154) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02080154(void) {
    func_020aaeb4();
    func_020aa048();
    if (DS_GLOBAL(s32, data_027e02a4) == 0) {
        DS_GLOBAL(s32, data_027e02a4) = 1;
    } else {
        DS_GLOBAL(s32, data_027e02a4) = 0;
    }
    func_0200fa74(DS_ADDR(data_021019f4) + DS_GLOBAL(s32, data_027e02a4) * 0x38);
    if (DS_GLOBAL(s32, data_027e02a4) == 0) {
        DS_GLOBAL(s32, data_027e02a4) = 1;
    } else {
        DS_GLOBAL(s32, data_027e02a4) = 0;
    }
    func_0200fa74(DS_ADDR(data_021019f4) + DS_GLOBAL(s32, data_027e02a4) * 0x38);
    func_02090d58(DS_ADDR(data_0210930c));
}
