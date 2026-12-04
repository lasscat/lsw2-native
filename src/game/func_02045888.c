/* Converted from lsw2-cpp (func_02045888) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02045888(ds_ptr arg0) {
    ds_ptr temp_r0;

    temp_r0                          = DS_FIELD_R(ds_ptr, arg0, 4);
    DS_FIELD_W(u16, temp_r0, 0x1A8, (u16) (DS_FIELD_R(u16, temp_r0, 0x1A8) & ~0x100));
}
