/* Converted from lsw2-cpp (func_020651d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020651d0(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 temp_r1;
    u32 temp_r2;
    u32 temp_r6;
    u32 temp_r9;
    u32 temp_r4;
    u32 temp_r8;

    if (arg3 != 0) {
        DS_GLOBAL(s32, data_027e02a8) |= 0x80;
    }
    if (arg1 != 0) {
        temp_r2 = DS_FIELD_R(s32, arg0, 0);
        temp_r8 = (u32) (temp_r2 << 0x10) >> 0xD;
        temp_r9 = ((u32) (temp_r2 & 0x7FFF0000) >> 0x10) * 0x10;
        if (arg3 != 0) {
            DC_FlushRange(arg1, temp_r9);
            GX_BeginLoadTex();
            GX_LoadTex(arg1, temp_r8, temp_r9);
            GX_EndLoadTex();
        } else {
            NNS_GfdRegisterNewVramTransferTask(0, temp_r8, arg1, temp_r9);
        }
    }
    if (arg2 != 0) {
        temp_r1 = DS_FIELD_R(s32, arg0, 8);
        temp_r4 = (u32) (temp_r1 << 0x10) >> 0xD;
        temp_r6 = ((u32) (temp_r1 & ~0xFFFF) >> 0x10) * 8;
        if (arg3 != 0) {
            DC_FlushRange(arg2, temp_r6);
            GX_BeginLoadTexPltt();
            GX_LoadTexPltt(arg2, temp_r4, temp_r6);
            GX_EndLoadTexPltt();
        } else {
            NNS_GfdRegisterNewVramTransferTask(1, temp_r4, arg2, temp_r6);
        }
    }
    DS_FIELD_W(u8, arg0, 0xC, (u8) (DS_FIELD_R(u8, arg0, 0xC) | 2));
    DS_GLOBAL(s32, data_027e02a8) &= ~0x80;
}
