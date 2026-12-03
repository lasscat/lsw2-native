/* Converted from lsw2-cpp (func_020199d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Manager to DS_VCALL */

// Configuration block copied into the object by the base constructor.
typedef struct Config {
    u8 pad[0x24];
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    u16 f3c;
    u16 f3e;
    u16 f40;
    u16 f42;
    u8 f44;
    u8 f45;} Config;

// Fixed-point 12.12 scalar passed by value to the inline setters below.
struct Fx {
    s32 v;
    Fx(s32 x) {
        v = x;
    }
};

static inline void SetScaleX(void *self, Fx x) {
    if (DS_FIELD_R(s32, self, 0xbc) != x.v) {
        DS_FIELD_W(s32, self, 0xbc, x.v);
        DS_FIELD_W(u8, self, 0xd1, 1);
    }
}

static inline void SetScaleY(void *self, Fx x) {
    if (DS_FIELD_R(s32, self, 0xc0) != x.v) {
        DS_FIELD_W(s32, self, 0xc0, x.v);
        DS_FIELD_W(u8, self, 0xd1, 1);
    }
}

ds_ptr func_020199d0(ds_ptr self, s32 a1, s32 a2, s32 a3) {
    Config cfg;
    cfg.f24 = 0;
    cfg.f28 = 0;
    cfg.f2c = 0;
    cfg.f30 = 0x1000;
    cfg.f34 = 0x1000;
    cfg.f38 = 0x1000;
    cfg.f3c = 0;
    cfg.f3e = 0;
    cfg.f40 = 0;
    cfg.f44 = 1;
    cfg.f45 = 1;
    func_02017908(self, 0x1000, a1, &cfg);
    DS_FIELD_W(ds_ptr, self, 0, (s32 *) DS_ADDR(data_020fd0a0));
    DS_FIELD_W(s32, self, 0xd4, a2);
    DS_FIELD_W(s32, self, 0xd8, a3);
    DS_FIELD_W(s32, self, 0xdc, 0);
    DS_FIELD_W(s32, self, 0xe0, 0);
    DS_FIELD_W(s32, self, 0xe4, 0);
    DS_FIELD_W(s32, self, 0xe8, 0);
    DS_FIELD_W(u8, self, 0xf4, 0x1f);
    DS_FIELD_W(u8, self, 0xf5, 0);
    DS_FIELD_W(u8, self, 0xf6, 0);
    ds_ptr mgr = (ds_ptr)(DS_ADDR(data_021019f4) + a1 * 0x38);
    DS_VCALL(mgr, 0x0cu, void (*)(ds_ptr, ds_ptr), mgr, self);
    DS_VCALL(mgr, 0x10u, void (*)(ds_ptr, ds_ptr), mgr, self);
    DS_FIELD_R(u32, self, 0x8) |= 1;
    DS_FIELD_R(u32, self, 0x8) |= 0x100000;
    SetScaleX(self, Fx(0x1000));
    SetScaleY(self, Fx(0x1000));
    return self;
}
