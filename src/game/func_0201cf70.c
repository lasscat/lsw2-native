/* Converted from lsw2-cpp (func_0201cf70) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

ds_ptr func_0201cf70(ds_ptr self, s32 a1, s32 a2, s32 a3, s32 a4) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr sp = ds_stack_alloc(0x48u);
    ds_ptr node;
    ds_ptr p;

    DS_FIELD_W(s32, sp, 0x24, 0);
    DS_FIELD_W(s32, sp, 0x28, 0);
    DS_FIELD_W(s32, sp, 0x2C, 0);
    DS_FIELD_W(s32, sp, 0x30, 0x1000);
    DS_FIELD_W(s32, sp, 0x34, 0x1000);
    DS_FIELD_W(s32, sp, 0x38, 0x1000);
    DS_FIELD_W(u16, sp, 0x3C, 0);
    DS_FIELD_W(u16, sp, 0x3E, 0);
    DS_FIELD_W(u16, sp, 0x40, 0);
    DS_FIELD_W(s8, sp, 0x44, 1);
    DS_FIELD_W(s8, sp, 0x45, 1);

    func_0200fe94(self, a1, a2, a4, (s32)sp);
    ds_stack_restore(sp_mark);

    DS_FIELD_W(ds_ptr, self, 0, DS_ADDR(data_020fd220));
    DS_FIELD_W(s32, self, 0x1bc, 0);
    DS_FIELD_W(u8, self, 0x1c0, 4);
    DS_FIELD_W(s32, self, 0x1c4, 0);
    DS_FIELD_W(u16, self, 0x186, (u16)(DS_FIELD_R(u16, self, 0x186) & ~2u));

    switch (DS_FIELD_R(u8, (ds_ptr)a3, 0x6c3) - 0x11) {
        case 1:
        case 8:
            func_0201d89c(self, 0);
            break;
        case 4:
        case 6:
        case 7:
            func_0201d89c(self, 2);
            break;
        case 2:
        case 3:
            func_0201d89c(self, 1);
            break;
        case 0:
        case 5:
            func_0201d89c(self, 3);
            break;
        default:
            break;
    }

    node = DS_FIELD_R(ds_ptr, self, 0xdc);
    p    = node + DS_FIELD_R(u16, node, 0xe);
    p    = node + DS_FIELD_R(u32, p, 0xc);
    func_020c6240((s32)p, 1, 0x3f000000);

    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8a, 1, 1, 0);

    DS_FIELD_W(u8, self, 0x1ae, 0x14);
    DS_FIELD_W(s32, self, 0x8, DS_FIELD_R(s32, self, 0x8) & ~1);
    DS_FIELD_W(s32, self, 0x1c8, 0);
    return self;
}
