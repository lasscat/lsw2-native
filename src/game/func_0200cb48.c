/* Converted from lsw2-cpp (func_0200cb48) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

ds_ptr func_0200cb48(ds_ptr self, s32 a1, s32 a2, s32 a3) {
    func_0200fe94(self, 0x8000, a1, a2, a3);
    // The derived class vtable stays in the ROM data, so the vptr is set by hand.
    DS_FIELD_W(ds_ptr, self, 0, (s32 *) DS_ADDR(data_020fcee8));
    DS_FIELD_W(u32, self, 0x1bc, 4);
    DS_FIELD_W(u8, self, 0x1c0, 0);
    DS_FIELD_W(u8, self, 0x1c1, 0);
    DS_FIELD_W(u8, self, 0x1c2, 0);
    DS_FIELD_W(u8, self, 0x1c6, 0);
    DS_FIELD_W(u32, self, 0x1c8, 0);
    DS_FIELD_W(u32, self, 0x1cc, 0);
    DS_FIELD_W(u32, self, 0x1d0, 0);
    DS_FIELD_W(u32, self, 0x1d4, 0);
    DS_FIELD_W(u32, self, 0x1dc, 0);
    u32 flags                      = DS_FIELD_R(u32, self, 0x8);
    flags |= 0x20;
    flags &= ~0x80;
    DS_FIELD_W(u32, self, 0x8, flags);
    func_02001990(self, 1, flags);
    DS_FIELD_W(u32, self, 0x84, 0x19);
    DS_FIELD_W(u16, self, 0x1c4, 0x78);
    DS_FIELD_W(ds_ptr, self, 0x10, (s32 *) &func_0200cc40);
    DS_FIELD_W(ds_ptr, self, 0x14, (s32 *) &func_0200cc2c);
    DS_FIELD_W(ds_ptr, self, 0x18, (s32 *) &func_0200ce88);
    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8a, 1, 1, 0);
    return self;
}
