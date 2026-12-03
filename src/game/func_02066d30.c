/* Converted from lsw2-cpp (func_02066d30) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02066d30(ds_ptr arg0, s32 arg1, s16 arg2) {
    void *temp_r0;
    ds_ptr temp_r0_2;

    DS_FIELD_W(s32, arg0, 0, 0);
    DS_FIELD_W(s32, arg0, 4, 0);
    DS_FIELD_W(ds_ptr, arg0, 0x10, NULL);
    DS_FIELD_W(s16, arg0, 0xC14, arg2);
    DS_FIELD_W(s16, arg0, 0xC16, 0);
    DS_FIELD_W(s16, arg0, 0xC18, 0);
    DS_FIELD_W(ds_ptr, arg0, 0x10, func_02066dec(arg0, arg1));
    temp_r0                        = DS_FIELD_R(ds_ptr, arg0, 0x10);
    temp_r0_2                      = arg0 + 0x14;
    DS_FIELD_W(s16, arg0, 0xC18, (s16) DS_FIELD_R(u8, temp_r0, 0));
    DS_FIELD_W(s16, arg0, 0xC16, (s16) DS_FIELD_R(u8, temp_r0, 1));
    DS_FIELD_W(ds_ptr, arg0, 0xC, temp_r0_2);
    DS_FIELD_W(ds_ptr, arg0, 8, temp_r0_2);
    func_0205e624(temp_r0_2, 0, 0xC00);
    func_02066e20(arg0, temp_r0 + 4);
    func_02066ed0(arg0, temp_r0 + DS_FIELD_R(u16, temp_r0, 2) + 4);
    return arg0;
}
