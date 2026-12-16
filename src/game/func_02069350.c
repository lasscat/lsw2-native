/* Converted from lsw2-cpp (func_02069350) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Constructor: initialise the object at self_va, read the saved mode/flag bytes,
 * then start the screen.  All fields are DS memory at byte/half/word widths. */
ds_ptr func_02069350(ds_ptr self_va, s32 arg1, ds_ptr arg2, s32 arg3, s32 arg4) {
    s32 i;
    u8 v;

    DS_FIELD_W(ds_ptr, self_va, 0x0, DS_ADDR(data_020fe77c));
    DS_FIELD_W(s32, self_va, 0x4, arg1);
    DS_FIELD_W(u16, self_va, 0x8, 0);
    func_0206d0d8(self_va + 0xc, 1);

    DS_FIELD_W(ds_ptr, self_va, 0x0, DS_ADDR(data_020fe7d8));
    DS_FIELD_W(ds_ptr, self_va, 0xc, DS_ADDR(data_020fe7f0));
    DS_FIELD_W(s32, self_va, 0x14, arg3);
    DS_FIELD_W(ds_ptr, self_va, 0x18, arg2);
    DS_FIELD_W(s32, self_va, 0x20, arg4);
    DS_FIELD_W(s32, self_va, 0x24, 10);
    DS_FIELD_W(u8, self_va, 0x28, 0);
    DS_FIELD_W(u8, self_va, 0x29, 0);
    DS_FIELD_W(u8, self_va, 0x2a, 0);
    DS_FIELD_W(u8, self_va, 0x2b, 0);

    func_02065600(DS_FIELD_R(ds_ptr, self_va, 0x18), 4);
    func_02065658(DS_FIELD_R(ds_ptr, self_va, 0x18), DS_FIELD_R(s32, self_va, 0x14));
    func_0206574c(DS_FIELD_R(ds_ptr, self_va, 0x18), 0, 0);
    func_0206653c(1, 0, 1, 3, 4, 5, 0);

    v = DS_FIELD_R(u8, DS_ADDR(data_02104364), 0x4e);
    DS_FIELD_W(u32, self_va, 0x1c, v);
    if (v > 2u) {
        DS_FIELD_W(u32, self_va, 0x1c, 0);
    }
    if (DS_FIELD_R(s32, self_va, 0x20) == 1) {
        DS_FIELD_W(u8, self_va, 0x28, 1);
    }
    func_020601d8((s32)DS_ADDR(data_02102900), arg3, 0x140, 5, 0);

    for (i = 0; i < 3; i++) {
        u32 off = 0x4bu + (u32)i;
        if (DS_FIELD_R(u8, DS_ADDR(data_02104364), off) == 1u) {
            DS_FIELD_W(u8, DS_ADDR(data_02104364), off, 0);
            DS_FIELD_W(u8, self_va, 0x2b, 1);
        }
    }
    if (DS_FIELD_R(u8, self_va, 0x2b) != 0u) {
        game_dialog_open(DS_ADDR(data_02102900), 1, 0x25, -1, 0, 0);
    } else {
        func_02069a8c((s32)self_va, 1);
    }
    return self_va;
}
