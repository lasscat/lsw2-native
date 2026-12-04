/* Converted from lsw2-cpp (func_0207ae4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0207ae4c(ds_ptr arg0) {
    u32 i;
    ds_ptr temp_r2;
    s32 f44;

    DS_FIELD_W(ds_ptr, arg0, 0u, DS_ADDR(data_020ff050));
    func_020660c0(DS_FIELD_R(ds_ptr, arg0, 0x18u), 2, 4, 0x5A, 0u);
    func_020536a8(DS_FIELD_R(ds_ptr, arg0, 0x14u), 0);
    i = 0u;
    do {
        ds_ptr slot_va = arg0 + i * 4u;
        temp_r2 = DS_FIELD_R(ds_ptr, slot_va, 0x1Cu);
        DS_FIELD_W(u32, temp_r2, 8u, DS_FIELD_R(u32, temp_r2, 8u) | 2u);
        DS_FIELD_W(ds_ptr, slot_va, 0x1Cu, 0u);
        i++;
    } while (i < 5u);
    f44 = DS_FIELD_R(s32, arg0, 0x44u);
    if (f44 != 0) {
        func_0205e860(f44);
    }
    DS_FIELD_W(s32, arg0, 0x44u, 0);
    func_0205365c(DS_FIELD_R(ds_ptr, arg0, 0x14u), 0);
    func_02067bd0((s32)(arg0 + 0xCu));
    func_0205e84c((s32)arg0);
    return arg0;
}
