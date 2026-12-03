/* Converted from lsw2-cpp (func_0200bd6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interface: unknown virtuals retain their observed vtable slots.
 * Declarations only: the original vtable remains in the ROM data. */
/* Lowered decl-only C++ vtable class EntityBFEC to DS_VCALL */

/* Spawn configuration copied into the entity by the base constructor. */
typedef struct EntityConfig {
    u8 pad[0x24];
    u32 f24;
    u32 f28;
    u32 f2c;
    u32 f30;
    u32 f34;
    u32 f38;
    u16 f3c;
    u16 f3e;
    u16 f40;
    u16 f42;
    u8 f44;
    u8 f45;} EntityConfig;

ds_ptr func_0200bd6c(ds_ptr self, s32 a1, ds_ptr a2, s32 a3, s32 a4) {
    EntityConfig cfg;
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
    func_0200fe94(self, a1, a3, a4, &cfg);
    DS_FIELD_W(ds_ptr, self, 0, (s32 *) DS_ADDR(data_020fcd98));
    DS_FIELD_W(u32, self, 0x1bc, DS_FIELD_R(u32, a2, 0));
    DS_FIELD_W(u32, self, 0x1c0, DS_FIELD_R(u32, a2, 0x4));
    DS_FIELD_W(u32, self, 0x1c4, DS_FIELD_R(u32, a2, 0x8));
    DS_FIELD_W(u8, self, 0x1d0, 0);
    DS_VCALL(self, 0x3cu, void (*)(ds_ptr), self);
    if (a3 == 0x276) {
        DS_FIELD_R(u32, self, 0x8) &= ~1;
    }
    return self;
}
