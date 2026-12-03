/* Converted from lsw2-cpp (func_0207e840) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207e840(ds_ptr arg0) {
    if (DS_FIELD_R(s32, arg0, 0x3C) != 0) {
        DS_FIELD_R(s32, DS_FIELD_R(s32, arg0, 0x3C), 0x8) |= 2;
    }
    func_0205365c(DS_FIELD_R(s32, arg0, 0x10), 0);
    func_0205ea38((s32) (arg0 + 0x14), 0);
    DS_FIELD_W(u8, arg0, 0x25, 0);
    func_0205ea38((s32) (arg0 + 0x14), 0);
    func_0207de1c((s32) arg0, DS_FIELD_R(u8, arg0, 0x25));
    DS_FIELD_W(u8, arg0, 0x27, 3);
    DS_FIELD_W(u8, arg0, 0x26, 0x10);
    func_0205e8d0((s32) (arg0 + 0x14));
}
