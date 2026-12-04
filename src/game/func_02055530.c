/* Converted from lsw2-cpp (func_02055530) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02055530(ds_ptr arg0, s32 arg1, ds_ptr arg2) {
    ds_ptr arr;
    ds_ptr p;
    s32 temp_r0;

    DS_FIELD_W(s32, arg0, 0, arg1);
    arr = ds_stack_alloc(0x18);
    p = arr;
    do {
        DS_FIELD_W(s32, p, 0, 0);
        p += 4;
    } while (p < arr + 0x18);
    func_02017e8c(arg2, arr);
    temp_r0 = DS_FIELD_R(s32, arr, 0) >> (func_0201aaec() + 5);
    DS_FIELD_W(s32, arg0, 0xC, temp_r0);
    DS_FIELD_W(s32, arg0, 4, temp_r0);
    DS_FIELD_W(s32, arg0, 0x10, DS_FIELD_R(s32, arr, 4) >> (func_0201aaec() + 5));
    DS_FIELD_W(s32, arg0, 8, DS_FIELD_R(s32, arr, 0x10) >> (func_0201aaec() + 5));
    DS_FIELD_W(s32, arg0, 0x14, DS_FIELD_R(s32, arr, 0x14) >> (func_0201aaec() + 5));
    return arg0;
}
