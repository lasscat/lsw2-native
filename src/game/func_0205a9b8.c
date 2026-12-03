/* Converted from lsw2-cpp (func_0205a9b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

extern s32 (*NNS_GfdDefaultFuncFreePlttVram)(s32);

void func_0205a9b8(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0) == 0) {
        return;
    }
    NNS_GfdDefaultFuncFreePlttVram(DS_FIELD_R(s32, arg0, 8));
    DS_FIELD_W(u8, arg0, 0, 0U);
}
