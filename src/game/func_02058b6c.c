/* Converted from lsw2-cpp (func_02058b6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// Object reached through a global pointer; only the slot 0x1c call is used.
/* Lowered decl-only C++ vtable class Dispatcher to DS_VCALL */

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;} Args;

typedef struct {
    u16 f0;
    u16 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad[0x15];} Params;

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u8 pad[0x4c];
    ds_ptr list[4];} Holder;

void func_02058b6c(ds_ptr unused, ds_ptr p_va) {
    Args *p = (p_va != 0u) ? DS_PTR(Args, p_va) : NULL;
    s32 i;
    ds_ptr e;

    if (func_02086e4c(DS_ADDR(data_02104d90), p->f0) == 0) {
        return;
    }

    if (DS_GLOBAL(u32, data_027e02a8) & 0x40) {
        if (DS_GLOBAL(ds_ptr, data_021092f4)->unknown1c() != 0) {
            return;
        }
    }

    if (DS_GLOBAL(u32, data_027e02a8) & 0x40) {
        if (*(u32 *) (*(u32 *) (DS_ADDR(data_02102900) + 4) + 4) == 0x1c) {
            return;
        }
        {
            Params prm;
            prm.f2 = p->f0;
            prm.f1 = p->f3;
            prm.f3 = p->f1;
            prm.f4 = p->f1;
            prm.f0 = p->f2;
            func_020b04f0(DS_ADDR(data_0210794c), 0x33, &prm, 0xff);
        }
        return;
    }

    if (*(u32 *) (*(u32 *) (DS_ADDR(data_02102900) + 4) + 4) == 0x1c) {
        return;
    }

    DS_GLOBAL(u32, data_02104d90) = (DS_GLOBAL(u32, data_02104d90) & ~1) | 1;

    for (i = 0; i < 4; i++) {
        e = DS_GLOBAL(Holder, data_0210930c).list[i];
        if (e == 0) {
            continue;
        }
        DS_FIELD_W(u8, e, 0x5d6, 1);
        DS_VCALL(e, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), e, 0, 0, 1, 0);
        if ((s8 *) e + 0x60 != (s8 *) DS_ADDR(data_020ff9b4)) {
            *(Vec3 *) ((s8 *) e + 0x60) = *(Vec3 *) DS_ADDR(data_020ff9b4);
        }
    }

    func_02060158(DS_ADDR(data_02102900), 1, 0x17, 5, p->f0, p->f1, p->f1, p->f2, p->f3);
}
