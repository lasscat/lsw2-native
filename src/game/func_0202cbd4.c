/* Converted from lsw2-cpp (func_0202cbd4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0202cbd4(ds_ptr arg0_va, ds_ptr arg1) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    *arg0 = *DS_PTR(s32, DS_ADDR(data_020fdc60) + (DS_FIELD_R(u8, arg1, 8) * 0x14));
}
