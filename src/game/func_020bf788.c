/* Converted from lsw2-cpp (func_020bf788) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020bf788(ds_ptr arg0, ds_ptr in_va) {
    ds_ptr temp_r0;

    temp_r0 = func_020be664(arg0, in_va);
    DS_FIELD_W(s32, arg0, 0x14u, (s32) (1u << (DS_FIELD_R(u8, temp_r0, 0x0u) + 0xFu)));
    DS_FIELD_W(s32, arg0, 0x18u, (s32) (1u << (DS_FIELD_R(u8, temp_r0, 0x1u) + 0xFu)));
    DS_FIELD_W(s32, arg0, 0x1Cu, (s32) (1u << (DS_FIELD_R(u8, temp_r0, 0x2u) + 0xFu)));
    DS_FIELD_W(s32, arg0, 0x20u, DS_FIELD_R(s32, temp_r0, 0x4u));
    DS_FIELD_W(s32, arg0, 0x24u, DS_FIELD_R(s32, temp_r0, 0x8u));
    DS_FIELD_W(s32, arg0, 0x28u, DS_FIELD_R(s32, temp_r0, 0xCu));
    return temp_r0 + 0x10u;
}
