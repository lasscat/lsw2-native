/* Converted from lsw2-cpp (func_020bf788) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020bf788(ds_ptr arg0) {
    void *temp_r0;

    temp_r0                      = func_020be664();
    DS_FIELD_W(s32, arg0, 0x14, (s32) (1 << (DS_FIELD_R(u8, temp_r0, 0) + 0xF)));
    DS_FIELD_W(s32, arg0, 0x18, (s32) (1 << (DS_FIELD_R(u8, temp_r0, 1) + 0xF)));
    DS_FIELD_W(s32, arg0, 0x1C, (s32) (1 << (DS_FIELD_R(u8, temp_r0, 2) + 0xF)));
    DS_FIELD_W(s32, arg0, 0x20, (s32) DS_FIELD_R(s32, temp_r0, 4));
    DS_FIELD_W(s32, arg0, 0x24, (s32) DS_FIELD_R(s32, temp_r0, 8));
    DS_FIELD_W(s32, arg0, 0x28, (s32) DS_FIELD_R(s32, temp_r0, 0xC));
    return temp_r0 + 0x10;
}
