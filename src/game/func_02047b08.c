/* Converted from lsw2-cpp (func_02047b08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02047b08(ds_ptr arg0) {
    s32 temp_r1;

    func_0204a1c4(DS_FIELD_R(s32, arg0, 4) + 0x5CE);
    temp_r1 = DS_FIELD_R(s32, arg0, 4);
    func_0204a400(temp_r1 + 0x5CE, temp_r1, DS_FIELD_R(s32, arg0, 0x10));
}
