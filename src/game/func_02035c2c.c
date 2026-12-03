/* Converted from lsw2-cpp (func_02035c2c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02035c2c(ds_ptr arg0, s8 arg1, s8 arg2, s8 arg3) {
    s32 sp4;
    s32 sp0;
    void **temp_r1;

    func_0205e624(arg0 + 0x54, 0, 0x10);
    DS_FIELD_W(s8, arg0, 0x30, 6);
    temp_r1                     = DS_FIELD_R(ds_ptr, arg0, 4);
    DS_FIELD_R(ds_ptr, *temp_r1, 0x3C)(&sp4, temp_r1, 6);
    DS_FIELD_W(s32, arg0, 0x10, sp4);
    temp_r1                      = DS_FIELD_R(ds_ptr, arg0, 4);
    DS_FIELD_R(ds_ptr, *temp_r1, 0x3C)(&sp0, temp_r1, 6);
    DS_FIELD_W(s32, arg0, 0x14, sp0);
    DS_FIELD_W(s8, arg0, 0x1C, arg3);
    DS_FIELD_W(s8, arg0, 0x1D, 0);
    DS_FIELD_W(s8, arg0, 0x5C, arg1);
    DS_FIELD_W(s8, arg0, 0x5D, func_020935f8(DS_ADDR(data_0210930c), arg1, (u8 *) DS_FIELD_R(ds_ptr, arg0, 4) + 0xB0));
    DS_FIELD_W(s8, arg0, 0x5E, arg2);
}
