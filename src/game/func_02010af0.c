/* Converted from lsw2-cpp (func_02010af0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02010af0(ds_ptr arg0) {
    s32 sp0;
    s32 *p;
    ds_ptr temp_r0;
    ds_ptr temp_r1;

    temp_r1 = DS_FIELD_R(ds_ptr, arg0, 0x190);
    if (temp_r1 == 0) {
        return;
    }
    if ((DS_FIELD_R(u8, temp_r1, 0x2E) == 0) && (DS_FIELD_R(u8, temp_r1, 0x2F) == 0)) {
        return;
    }
    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0x148);
    p       = &sp0;
    if (temp_r0 != 0) {
        sp0 = DS_FIELD_R(s32, temp_r0, 0x0);
    } else {
        sp0 = 0;
    }
    if (func_0205c69c(DS_FIELD_R(ds_ptr, arg0, 0x190), arg0, arg0 + 0x8C, *p >> 0xC) == 0) {
        return;
    }
    DS_FIELD_W(u16, arg0, 0x1A8, (u16) (DS_FIELD_R(u16, arg0, 0x1A8) | 0x200));
}
