/* Converted from lsw2-cpp (func_0200af90) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

typedef struct {
    s32 x, y, z;
} V3;

typedef struct ModelInfo {
    u8 pad[4];
    u16 h4;
} ModelInfo;

typedef struct ModelRef {
    u8 pad[8];
    ds_ptr info;
} ModelRef;

typedef struct Pair {
    u16 a;
    u16 b;
} Pair;

typedef struct Actor {
    ds_ptr vtable;
    u8 pad04[0xbc - 4];
    V3 scale;        /* 0xbc */
    u8 padc8[0xd1 - 0xc8];
    u8 dirty;        /* 0xd1 */
    u8 padd2[0x148 - 0xd2];
    ds_ptr model;    /* 0x148 */
    u8 pad14c[0x1bc - 0x14c];
    u16 h1bc;
    u8 b1be;
    u8 b1bf;
} Actor;

static inline void actor_set_scale(Actor *self, const V3 *v) {
    if (self->scale.x != v->x || self->scale.y != v->y || self->scale.z != v->z) {
        if (&self->scale != v) {
            self->scale = *v;
        }
        self->dirty = 1u;
    }
}

ds_ptr func_0200af90(ds_ptr self_va, s32 a1, s32 idx, s32 scale, s32 a4, s32 a5) {
    const Pair *pairs = DS_PTR(Pair, DS_ADDR(data_020e5cc0));
    Actor *self       = DS_PTR(Actor, self_va);
    V3 scaled;
    s32 v;
    u16 b;

    func_0200fe94(self_va, a1, (s32)pairs[idx].a, a4, a5);
    /* The derived class vtable stays in the ROM data, so the vptr is set by hand. */
    DS_FIELD_W(ds_ptr, self_va, 0u, DS_ADDR(data_020fcd30));
    self->b1be = 0u;
    self->b1bf = (u8)idx;

    scaled.x = (s32)((u32)scale << 12);
    scaled.y = scaled.x;
    scaled.z = scaled.x;
    actor_set_scale(self, &scaled);

    DS_VCALL(self_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self_va, 0, 0, 0, 0);
    if (idx == 7) {
        DS_VCALL(self_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self_va, 138, 0, 0, 0);
    }

    if (self->model != 0u) {
        ds_ptr info_va = DS_PTR(ModelRef, self->model)->info;
        v              = (s32)((u32)DS_PTR(ModelInfo, info_va)->h4 << 12);
    } else {
        v = 0;
    }
    self->h1bc = (u16)(v >> 12);

    b = pairs[idx].b;
    if (b != 201u) {
        func_020b95bc(b, self_va);
    }
    return self_va;
}
