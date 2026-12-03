/* Converted from lsw2-cpp (func_020acbc4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020acbc4(ds_ptr arg0) {
    void *temp_r2;

    func_020aaf54(arg0 + 4);
    temp_r2 = DS_FIELD_R(ds_ptr, arg0, 8);
    NNS_G3dRenderObjInit(arg0 + 0x20, temp_r2 + DS_FIELD_R(s32, (temp_r2 + DS_FIELD_R(u16, temp_r2, 0xE)), 0xC));
    DS_FIELD_W(s8, arg0, 0x1C, 1);
}
