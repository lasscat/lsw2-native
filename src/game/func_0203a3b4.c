/* Converted from lsw2-cpp (func_0203a3b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0203a3b4(ds_ptr arg0) {
    ds_ptr temp_r0;
    ds_ptr temp_r2;
    u16 flags;

    DS_FIELD_W(u8, arg0, 0xdu, 0u);
    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0x4u);
    temp_r2 = temp_r0 + 0x60u;
    if (temp_r2 != DS_ADDR(data_020ff9b4)) {
        DS_FIELD_W(u32, temp_r2, 0x0u, DS_FIELD_R(u32, DS_ADDR(data_020ff9b4), 0x0u));
        DS_FIELD_W(u32, temp_r2, 0x4u, DS_FIELD_R(u32, DS_ADDR(data_020ff9b4), 0x4u));
        DS_FIELD_W(u32, temp_r2, 0x8u, DS_FIELD_R(u32, DS_ADDR(data_020ff9b4), 0x8u));
    }
    DS_FIELD_W(u8, temp_r0, 0x6bau, 1u);
    flags = DS_FIELD_R(u16, DS_ADDR(data_020f6bc2),
                       (u32)DS_FIELD_R(u8, temp_r0, 0x6c3u) * 0x24u);
    if ((flags & 0x40u) == 0u) {
        func_02004acc(temp_r0);
    }
    DS_FIELD_W(u32, arg0, 0x18u,
               (u32)DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, arg0, 0x4u), 0x5dau));
}
