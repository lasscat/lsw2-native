/* Converted from lsw2-cpp (func_02038a14) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02038a14(ds_ptr arg0) {
    s16 temp_r2;
    void *temp_r0;
    void *temp_r1;

    temp_r1 = DS_FIELD_R(ds_ptr, arg0, 4);
    if ((!(DS_FIELD_R(u16, temp_r1, 0x5CE) & 1) ||
         ((temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0x10), (temp_r0 != NULL)) && (DS_FIELD_R(s32, temp_r0, 0x194) == 0)) ||
         (temp_r2 = DS_FIELD_R(s16, temp_r1, 0x6B6), (DS_FIELD_R(u8, arg0, 0x18) != temp_r2)) ||
         (DS_FIELD_R(s32, temp_r1, 8) & 0x802) || (temp_r2 == 0)) &&
        (DS_FIELD_R(u8, arg0, 0xD) == 2)) {
        DS_FIELD_W(u8, arg0, 0xD, 4U);
        func_02038aa8(arg0);
    }
    DS_FIELD_W(u8, arg0, 0x18, (u8) DS_FIELD_R(s16, DS_FIELD_R(ds_ptr, arg0, 4), 0x6B6));
}
