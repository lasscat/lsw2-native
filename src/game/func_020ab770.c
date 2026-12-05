/* Converted from lsw2-cpp (func_020ab770) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ab770(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    s32 temp_r6;
    s32 temp_r8;
    ds_ptr temp_r1;
    ds_ptr temp_r2;
    if (DS_FIELD_R(u16, arg0, 0x14) & 1) {
        temp_r2                         = DS_FIELD_R(ds_ptr, arg0, 0xC);
        temp_r1                         = DS_FIELD_R(ds_ptr, arg0, 8);
        DS_FIELD_W(s32, temp_r2, 8, (s32) DS_FIELD_R(s32, temp_r1, 0));
        DS_FIELD_W(s32, temp_r2, 0x18, (s32) DS_FIELD_R(s32, temp_r1, 4));
        DS_FIELD_W(s32, temp_r2, 0x2C, (s32) DS_FIELD_R(s32, temp_r1, 8));
    }
    temp_r8 = func_020ab648(arg0);
    temp_r6 = func_020ab6a0(arg0, arg1);
    if (arg4 != 0) {
        DC_FlushRange(arg2, arg3);
        GX_BeginLoadTex();
        GX_LoadTex(arg2, temp_r8 + temp_r6, arg3);
        GX_EndLoadTex();
        return 1;
    }
    if (NNS_GfdRegisterNewVramTransferTask(0, temp_r8 + temp_r6, arg2, arg3) != 0) {
        return 1;
    }
    return 0;
}
