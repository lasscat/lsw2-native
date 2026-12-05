/* Converted from lsw2-cpp (func_02042f54) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02042f54(ds_ptr arg0) {
    ds_ptr p;

    DS_FIELD_W(u8, arg0, 0xD, 0);
    p                          = (u32)DS_FIELD_R(ds_ptr, arg0, 4) + 0x60;
    if (p != DS_ADDR(data_020ff9b4)) {
        DS_FIELD_W(u32, p, 0x0, DS_FIELD_R(u32, DS_ADDR(data_020ff9b4), 0x0));
        DS_FIELD_W(u32, p, 0x4, DS_FIELD_R(u32, DS_ADDR(data_020ff9b4), 0x4));
        DS_FIELD_W(u32, p, 0x8, DS_FIELD_R(u32, DS_ADDR(data_020ff9b4), 0x8));
    }
    DS_FIELD_W(s8, DS_FIELD_R(ds_ptr, arg0, 4), 0x6BA, 1);
    func_02004acc(DS_FIELD_R(ds_ptr, arg0, 4));
}
