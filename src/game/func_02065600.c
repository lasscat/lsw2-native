/* Converted from lsw2-cpp (func_02065600) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02065600(ds_ptr arg0, s32 arg1) {
    s32 temp_r0;

    if (DS_FIELD_R(s32, arg0, 0) != arg1) {
        func_020655d8(arg0);
        DS_FIELD_W(s32, arg0, 0, arg1);
        func_020654bc(arg1, 0);
    }
    temp_r0                      = (arg1 * 0x38) + DS_ADDR(data_021047fc);
    DS_FIELD_W(s32, arg0, 4, temp_r0);
    DS_FIELD_W(s32, arg0, 8, (s32) (temp_r0 + 0x1C));
    DS_FIELD_W(s32, arg0, 0x18, (s32) DS_FIELD_R(u8, DS_FIELD_R(s32, arg0, 4), 0xE));
}
