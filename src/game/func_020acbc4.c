/* Converted from lsw2-cpp (func_020acbc4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020acbc4(ds_ptr arg0, u16 arg1) {
    ds_ptr temp_r2;
    u32 off_e;
    s32 off_c;

    func_020aaf54(arg0 + 4u, arg1);
    temp_r2 = DS_FIELD_R(ds_ptr, arg0, 8);
    off_e = DS_FIELD_R(u16, temp_r2, 0xE);
    off_c = DS_FIELD_R(s32, temp_r2 + off_e, 0xC);
    NNS_G3dRenderObjInit(arg0 + 0x20u, temp_r2 + (u32)off_c);
    DS_FIELD_W(s8, arg0, 0x1C, 1);
}
