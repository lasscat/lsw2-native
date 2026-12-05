/* Converted from lsw2-cpp (func_0200cb48) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

ds_ptr func_0200cb48(ds_ptr self, s32 a1, s32 a2, s32 a3) {
    u32 flags;

    func_0200fe94(self, 0x8000, a1, a2, a3);
    /* The derived class vtable stays in the ROM data, so the vptr is set by hand. */
    DS_FIELD_W(ds_ptr, self, 0u, DS_ADDR(data_020fcee8));
    DS_FIELD_W(u32, self, 0x1bcu, 4u);
    DS_FIELD_W(u8, self, 0x1c0u, 0u);
    DS_FIELD_W(u8, self, 0x1c1u, 0u);
    DS_FIELD_W(u8, self, 0x1c2u, 0u);
    DS_FIELD_W(u8, self, 0x1c6u, 0u);
    DS_FIELD_W(u32, self, 0x1c8u, 0u);
    DS_FIELD_W(u32, self, 0x1ccu, 0u);
    DS_FIELD_W(u32, self, 0x1d0u, 0u);
    DS_FIELD_W(u32, self, 0x1d4u, 0u);
    DS_FIELD_W(u32, self, 0x1dcu, 0u);

    flags = DS_FIELD_R(u32, self, 0x8u);
    flags |= 0x20u;
    flags &= ~0x80u;
    DS_FIELD_W(u32, self, 0x8u, flags);
    func_02001990(self, 1);

    DS_FIELD_W(u32, self, 0x84u, 0x19u);
    DS_FIELD_W(u16, self, 0x1c4u, 0x78u);
    DS_FIELD_W(ds_ptr, self, 0x10u, DS_ADDR(func_0200cc40));
    DS_FIELD_W(ds_ptr, self, 0x14u, DS_ADDR(func_0200cc2c));
    DS_FIELD_W(ds_ptr, self, 0x18u, DS_ADDR(func_0200ce88));
    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8a, 1, 1, 0);
    return self;
}
