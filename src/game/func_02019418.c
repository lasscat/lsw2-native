/* Converted from lsw2-cpp (func_02019418) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02019418(ds_ptr arg0, ds_ptr arg1) {
    if (DS_FIELD_R(u8, arg0, 0x1C1) != 0) {
        return;
    }
    if ((DS_FIELD_R(s32, arg0, 8) & 2) == 2) {
        return;
    }
    if (DS_FIELD_R(s32, arg1, 0) != 0) {
        return;
    }
    func_02018f68(arg0, DS_FIELD_R(u8, arg1, 4));
}
