/* Converted from lsw2-cpp (func_020ab958) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ab958(ds_ptr arg0) {
    void *temp_r3;
    void *temp_r4;
    s32 temp_r1;

    temp_r3 = (u8 *) DS_FIELD_R(ds_ptr, arg0, 4) + DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 4), 0xe);
    temp_r4 = (u8 *) DS_FIELD_R(ds_ptr, arg0, 4) + DS_FIELD_R(s32, temp_r3, 0xc);
    temp_r4 = (u8 *) temp_r4 + DS_FIELD_R(s32, temp_r4, 8);
    temp_r1 = (u8 *) temp_r4 + DS_FIELD_R(u16, temp_r4, 0xa);
    temp_r1 = (u8 *) temp_r4 + DS_FIELD_R(s32, temp_r1, 8);
    temp_r1 = DS_FIELD_R(s32, temp_r1, 0x14);
    if ((u16) temp_r1 != (u16) DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 0xc), 8)) {
        func_020ab9cc(arg0, temp_r4, DS_FIELD_R(ds_ptr, arg0, 0xc));
        func_020abad0(arg0, temp_r4, DS_FIELD_R(ds_ptr, arg0, 0xc));
    }
    return 1;
}
