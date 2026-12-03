/* Converted from lsw2-cpp (func_02095854) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02095854(void) {
    s32 sp10[3];
    s32 spC;
    s32 sp8;
    s32 sp4;
    s32 sp0;

    spC = 3;
    NNS_G3dGeBufferOP_N(0x10, &spC, 1);
    NNS_G3dGeBufferOP_N(0x15, NULL, 0);
    sp8 = 2;
    NNS_G3dGeBufferOP_N(0x10, &sp8, 1);
    MTX_Identity33_(DS_ADDR(data_027e0cd0));
    DS_FIELD_W(s32, DS_ADDR(NNS_G3dGlb), 0xFC, (s32) (DS_FIELD_R(s32, DS_ADDR(NNS_G3dGlb), 0xFC) & ~0xA4));
    func_020c42dc(DS_ADDR(data_020ff9b4));
    sp10[0] = 0x1000;
    sp10[1] = 0x1000;
    sp10[2] = 0x1000;
    func_020c4304(sp10);
    func_020c4234();
    sp4 = 0x7FFFFFFF;
    NNS_G3dGeBufferOP_N(0x30, &sp4, 1);
    sp0 = 0xFFFF;
    NNS_G3dGeBufferOP_N(0x31, &sp0, 1);
}
