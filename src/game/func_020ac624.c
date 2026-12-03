/* Converted from lsw2-cpp (func_020ac624) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020ac624(ds_ptr arg0, s32 arg1) {
    s32 temp_r4;
    s32 temp_r5;

    temp_r5                      = GX_GetSizeOfTex();
    temp_r4                      = GX_GetSizeOfTexPltt();
    DS_FIELD_W(s32, arg0, 0x4C, arg1);
    NNS_GfdInitLnkTexVramManager(temp_r5, DS_FIELD_R(s32, arg0, 0x4C), DS_ADDR(data_0210a30c), 0x800, 1);
    NNS_GfdInitLnkPlttVramManager(temp_r4, DS_ADDR(data_0210ab0c), 0x800, 1);
}
