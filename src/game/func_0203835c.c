/* Converted from lsw2-cpp (func_0203835c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity3835C to DS_VCALL */

// Default state block copied into the object; it stays in the ROM data.
void func_0203835c(ds_ptr obj) {
    func_0200c834(DS_FIELD_R(ds_ptr, obj, 0x4), 4);
    func_0200c834(DS_FIELD_R(ds_ptr, obj, 0x4), 5);
    DS_FIELD_R(ds_ptr, obj, 0x4)->unknown30(0x20d, 1);
    DS_FIELD_R(ds_ptr, obj, 0x4)->unknown34(1);
    DS_FIELD_R(ds_ptr, obj, 0x4)->action(0x47, 0, 1, 0);
    u32 *dst = (u32 *) ((s8 *) DS_FIELD_R(ds_ptr, obj, 0x4) + 0x60);
    if (dst != DS_ADDR(data_020ff9b4)) {
        DS_FIELD_W(u32, dst, 0x0, DS_ADDR(data_020ff9b4)[0]);
        DS_FIELD_W(u32, dst, 0x4, DS_ADDR(data_020ff9b4)[1]);
        DS_FIELD_W(u32, dst, 0x8, DS_ADDR(data_020ff9b4)[2]);
    }
    DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, obj, 0x4), 0x8) |= 0x800;
    DS_FIELD_W(u32, DS_FIELD_R(ds_ptr, obj, 0x4), 0x84, 0x1d);
    DS_FIELD_W(u8, obj, 0xd, 1);
}
