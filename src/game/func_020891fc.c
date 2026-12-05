/* Converted from lsw2-cpp (func_020891fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020891fc(s32 arg0) {
    DS_FIELD_W(u8, arg0, 0x10u, 0xffu);
    DS_FIELD_W(u8, arg0, 0x11u, 0u);
    DS_FIELD_W(s32, arg0, 0xcu, -1);
    if ((ds_ptr)arg0 != DS_ADDR(data_020ff9b4)) {
        DS_FIELD_W(u32, arg0, 0x0u, DS_FIELD_R(u32, DS_ADDR(data_020ff9b4), 0x0u));
        DS_FIELD_W(u32, arg0, 0x4u, DS_FIELD_R(u32, DS_ADDR(data_020ff9b4), 0x4u));
        DS_FIELD_W(u32, arg0, 0x8u, DS_FIELD_R(u32, DS_ADDR(data_020ff9b4), 0x8u));
    }
    DS_FIELD_W(u8, arg0, 0x12u, 0u);
    DS_FIELD_W(u8, arg0, 0x13u, 0u);
    DS_FIELD_W(u8, arg0, 0x14u, 0u);
}
