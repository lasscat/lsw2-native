/* Converted from lsw2-cpp (func_02085480) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02085480(ds_ptr arg0) {
    ds_ptr temp_r0;
    ds_ptr temp_r0_2;
    ds_ptr temp_r0_3;
    ds_ptr fn;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ff3e0));
    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0x24);
    if (temp_r0 != 0) {
        fn = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, temp_r0, 0), 4);
        DS_ICALL(fn, void (*)(ds_ptr), temp_r0);
    }
    temp_r0_2 = DS_FIELD_R(ds_ptr, arg0, 0x28);
    if (temp_r0_2 != 0) {
        fn = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, temp_r0_2, 0), 4);
        DS_ICALL(fn, void (*)(ds_ptr), temp_r0_2);
    }
    temp_r0_3 = DS_FIELD_R(ds_ptr, arg0, 0x2C);
    if (temp_r0_3 != 0) {
        fn = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, temp_r0_3, 0), 4);
        DS_ICALL(fn, void (*)(ds_ptr), temp_r0_3);
    }
    func_020e47fc(arg0 + 0x30, 8, 0xC, DS_ADDR(func_0206afa4));
    func_0205e84c(arg0);
    return arg0;
}
