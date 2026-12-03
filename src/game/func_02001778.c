/* Converted from lsw2-cpp (func_02001778) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02001778(ds_ptr arg0, s32 arg1, s32 arg2) {
    ds_ptr temp_r0;
    DS_FIELD_W(s32, arg0, 4, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fcc68));
    DS_FIELD_W(s32, arg0, 8, 0);
    DS_FIELD_W(u16, arg0, 0xc, arg1);
    DS_FIELD_W(u8, arg0, 0xe, 0xff);
    DS_FIELD_W(u8, arg0, 0xf, 0);
    if (arg2 == 0) {
        DS_FIELD_W(s32, arg0, 8, 0x80000000);
    }
    temp_r0 = DS_ADDR(data_021019f4) + arg2 * 0x38;
    DS_VCALL(temp_r0, 0x8, s32(*)(ds_ptr, ds_ptr), temp_r0, arg0);
    return (s32) arg0;
}
