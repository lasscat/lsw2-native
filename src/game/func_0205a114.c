/* Converted from lsw2-cpp (func_0205a114) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

extern s32 (*NNS_GfdDefaultFuncFreeTexVram)(s32);

void func_0205a114(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 9) == 0) {
        return;
    }
    NNS_GfdDefaultFuncFreeTexVram(DS_FIELD_R(s32, arg0, 0x10));
    DS_FIELD_W(u8, arg0, 9, 0U);
}
