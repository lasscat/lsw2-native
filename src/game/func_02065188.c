/* Converted from lsw2-cpp (func_02065188) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02065188(ds_ptr arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0) {
        return;
    }
    if (arg2 != 0) {
        NNS_G3dTexLoad(arg1, 1);
        NNS_G3dPlttLoad(arg1, 1);
    } else {
        func_020652f4(arg0, arg1);
    }
    DS_FIELD_W(u8, arg0, 0xC, (u8) (DS_FIELD_R(u8, arg0, 0xC) | 2));
}
