/* Converted from lsw2-cpp (func_02026e7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface for the entity type handled here. The virtual observed at
// slot 0x08 returns a value in this translation unit, so the interface is
// declared separately from the other Entity declarations.
// Declarations only: the original vtable stays in the ROM data.
/* Lowered decl-only C++ vtable class Entity26 to DS_VCALL */

void func_02026e7c(ds_ptr self, ds_ptr arg1) {
    u16 id;
    s32 res;
    void *target;

    id = DS_FIELD_R(u16, *arg1, 0xc);
    if (id != 1 && id != 0x10) {
        return;
    }
    if (self == 0) {
        return;
    }
    func_020140f8(self);
    res = DS_VCALL(self, 0x08u, s32 (*)(ds_ptr), self);
    DS_FIELD_R(u32, self, 0x8) |= 2;
    id = DS_FIELD_R(u16, self, 0x212);
    if (id == 0x5d) {
        target = func_02015138(0x5c, 0, (void *) (self + 0x8c));
    } else {
        target = func_02015138(id, 0, (void *) (self + 0x8c));
    }
    if (res != -1) {
        DS_FIELD_W(s32, target, 0x1b4, res);
    }
}
