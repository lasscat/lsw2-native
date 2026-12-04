/* Converted from lsw2-cpp (func_020bff38) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020bff38(ds_ptr arg0, ds_ptr in_va) {
    ds_ptr temp_r0;

    temp_r0 = func_020be664(arg0, in_va);
    func_020bf7e8(arg0, DS_FIELD_R(s32, temp_r0, 0x0u));
    DS_FIELD_W(s32, arg0, 0x14u, DS_FIELD_R(s32, temp_r0, 0x4u));
    DS_FIELD_W(s32, arg0, 0x18u, DS_FIELD_R(s32, temp_r0, 0x8u));
    DS_FIELD_W(s32, arg0, 0x1Cu, DS_FIELD_R(s32, temp_r0, 0xCu));
    DS_FIELD_W(s32, arg0, 0x20u, DS_FIELD_R(s32, temp_r0, 0x10u));
    return temp_r0 + 0x14u;
}
