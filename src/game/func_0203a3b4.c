/* Converted from lsw2-cpp (func_0203a3b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0203a3b4(ds_ptr arg0) {
    void *temp_r0;
    void *temp_r2;

    DS_FIELD_W(s8, arg0, 0xD, 0);
    temp_r0                    = DS_FIELD_R(ds_ptr, arg0, 4);
    temp_r2                    = temp_r0 + 0x60;
    if (temp_r2 != DS_ADDR(data_020ff9b4)) {
        DS_FIELD_W(s32, temp_r2, 0, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 0));
        DS_FIELD_W(s32, temp_r2, 4, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 4));
        DS_FIELD_W(s32, temp_r2, 8, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 8));
    }
    DS_FIELD_W(s8, DS_FIELD_R(ds_ptr, arg0, 4), 0x6BA, 1);
    temp_r0                                             = DS_FIELD_R(ds_ptr, arg0, 4);
    if (!(*((u16 *) (DS_ADDR(data_020f6bc2) + (DS_FIELD_R(u8, temp_r0, 0x6C3) * 0x24))) & 0x40)) {
        func_02004acc(temp_r0);
    }
    DS_FIELD_W(s32, arg0, 0x18, (s32) DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, arg0, 4), 0x5DA));
}
