/* Converted from lsw2-cpp (func_0205a9ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

extern s32 (*NNS_GfdDefaultFuncAllocPlttVram)(s32, s32, s32);

void func_0205a9ec(ds_ptr arg0) {
    s32 temp_r0;

    if (DS_FIELD_R(u8, arg0, 0) != 0) {
        return;
    }
    temp_r0                   = NNS_GfdDefaultFuncAllocPlttVram(DS_FIELD_R(u16, arg0, 2) * 2, 0, 0);
    DS_FIELD_W(s32, arg0, 8, temp_r0);
    if (temp_r0 == 0) {
        return;
    }
    DS_FIELD_W(u8, arg0, 0, 1U);
    func_0205aa40(arg0);
}
