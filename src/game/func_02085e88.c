/* Converted from lsw2-cpp (func_02085e88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02085e88(s32 arg0, s8 arg1) {
    s32 sp0;

    func_02085948();
    DS_GLOBAL(s32, data_027e02a8) |= 0x100;
    DS_FIELD_W(s8, DS_ADDR(data_02104364), 0x4E, arg1);
    if (func_0206316c(arg1) == 0) {
        return 0;
    }
    func_02085dd0(arg0, (arg1 * 0xC) + DS_ADDR(data_02104388));
    func_0208f108((DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A) * 0xC) + (arg0 + 4));
    func_0208c830(arg0 + 0x34);
    func_02063118(arg0 + 0x52, 0x12);
    func_02063118(arg0 + 0x4488, 8);
    func_02063118(arg0 + 0x44CC, 0xD);
    func_02063118(arg0 + 0x44DC, 0xD);
    func_02063118(arg0 + 0x44EC, 0x20);
    func_02063118(arg0 + 0x450C, 5);
    func_02063118(arg0 + 0x4514, 4);
    func_02063118(arg0 + 0x4518, 4);
    func_02063118(arg0 + 0x451C, 3);
    func_02063118(arg0 + 0x4520, 3);
    func_02063118(&sp0, 4);
    return 1;
}
