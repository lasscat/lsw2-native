/* Converted from lsw2-cpp (func_020199d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Manager to DS_VCALL */

// Fixed-point 12.12 scalar helper.
static inline void SetScaleX(ds_ptr self, s32 x) {
    if (DS_FIELD_R(s32, self, 0xbc) != x) {
        DS_FIELD_W(s32, self, 0xbc, x);
        DS_FIELD_W(u8, self, 0xd1, 1);
    }
}

static inline void SetScaleY(ds_ptr self, s32 x) {
    if (DS_FIELD_R(s32, self, 0xc0) != x) {
        DS_FIELD_W(s32, self, 0xc0, x);
        DS_FIELD_W(u8, self, 0xd1, 1);
    }
}

ds_ptr func_020199d0(ds_ptr self, s32 a1, s32 a2, s32 a3) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr cfg = ds_stack_alloc(0x48u);
    DS_FIELD_W(s32, cfg, 0x24, 0);
    DS_FIELD_W(s32, cfg, 0x28, 0);
    DS_FIELD_W(s32, cfg, 0x2c, 0);
    DS_FIELD_W(s32, cfg, 0x30, 0x1000);
    DS_FIELD_W(s32, cfg, 0x34, 0x1000);
    DS_FIELD_W(s32, cfg, 0x38, 0x1000);
    DS_FIELD_W(u16, cfg, 0x3c, 0);
    DS_FIELD_W(u16, cfg, 0x3e, 0);
    DS_FIELD_W(u16, cfg, 0x40, 0);
    DS_FIELD_W(u8, cfg, 0x44, 1);
    DS_FIELD_W(u8, cfg, 0x45, 1);
    func_02017908(self, 0x1000, a1, (s32)cfg);
    ds_stack_restore(sp_mark);
    DS_FIELD_W(ds_ptr, self, 0, DS_ADDR(data_020fd0a0));
    DS_FIELD_W(s32, self, 0xd4, a2);
    DS_FIELD_W(s32, self, 0xd8, a3);
    DS_FIELD_W(s32, self, 0xdc, 0);
    DS_FIELD_W(s32, self, 0xe0, 0);
    DS_FIELD_W(s32, self, 0xe4, 0);
    DS_FIELD_W(s32, self, 0xe8, 0);
    DS_FIELD_W(u8, self, 0xf4, 0x1f);
    DS_FIELD_W(u8, self, 0xf5, 0);
    DS_FIELD_W(u8, self, 0xf6, 0);
    {
        ds_ptr mgr = DS_ADDR(data_021019f4) + (u32)a1 * 0x38u;
        DS_VCALL(mgr, 0x0cu, void (*)(ds_ptr, ds_ptr), mgr, self);
        DS_VCALL(mgr, 0x10u, void (*)(ds_ptr, ds_ptr), mgr, self);
    }
    DS_FIELD_R(u32, self, 0x8) |= 1u;
    DS_FIELD_R(u32, self, 0x8) |= 0x100000u;
    SetScaleX(self, 0x1000);
    SetScaleY(self, 0x1000);
    return self;
}
