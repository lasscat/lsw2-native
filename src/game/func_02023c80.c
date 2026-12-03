/* Converted from lsw2-cpp (func_02023c80, branch tier) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity (slot 0x24 = action) to DS_VCALL */

typedef struct Rot {
    u16 x;
    u16 y;
    u16 z;
    u16 w;
} Rot;

typedef struct Vec {
    s32 x;
    s32 y;
    s32 z;
} Vec;

typedef struct Obj {
    u8 pad0[0xca];
    u16 ang;
    u8 padcc[0x218 - 0xcc];
    ds_ptr slot[6];
} Obj;

static inline void set_ang(ds_ptr e, u16 a) {
    if (DS_FIELD_R(u16, e, 0xca) != a) {
        DS_FIELD_W(u16, e, 0xca, a);
        DS_FIELD_W(u8, e, 0xd0, 1);
    }
}

static inline void model_ang0(ds_ptr e) {
    DS_FIELD_W(u16, DS_FIELD_R(ds_ptr, e, 0x20), 0x34, DS_FIELD_R(u16, e, 0xca));
}

enum {
    SLOT_COUNT = 6,
    ANGLE_STEP = 0x2aaa /* 0x10000 / 6: one sixth of a turn per slot */
};

ds_ptr func_02023c80(ds_ptr obj_va, s32 kind, u32 flags, ds_ptr transform) {
    Obj *obj = DS_PTR(Obj, obj_va);
    func_02011384(obj_va, (u32)kind, flags, (s32)transform);
    DS_FIELD_W(u32, obj_va, 0x0, DS_ADDR(data_020fd8e0));
    if (kind != 0xf7) {
        ds_ptr sp_mark  = ds_stack_mark();
        ds_ptr mtxB_va  = ds_stack_alloc(0x48u);
        ds_ptr mtxA_va  = ds_stack_alloc(0x48u);
        ds_ptr scale_va = ds_stack_alloc((u32)sizeof(Vec));
        ds_ptr rotA_va  = ds_stack_alloc((u32)sizeof(Rot));
        ds_ptr rotB_va  = ds_stack_alloc((u32)sizeof(Rot));
        Vec *scale      = DS_PTR(Vec, scale_va);
        Rot *rotA       = DS_PTR(Rot, rotA_va);
        Rot *rotB       = DS_PTR(Rot, rotB_va);
        u16 step        = ANGLE_STEP;
        u16 ang         = obj->ang;
        s32 i;
        for (i = 0; i < SLOT_COUNT; i++) {
            if (kind == 0xf4) {
                scale->x = 0x1000;
                scale->y = 0x1000;
                scale->z = 0x1000;
                rotA->x  = 0;
                rotA->y  = obj->ang;
                rotA->z  = 0;
                func_020accac(mtxB_va, obj_va + 0xb0u, rotA_va, scale_va);
                obj->slot[i] = func_02015138(0xf3u, 0u, mtxB_va);
            } else if (kind == 0xf6) {
                scale->x = 0x1000;
                scale->y = 0x1000;
                scale->z = 0x1000;
                rotB->x  = 0;
                rotB->y  = obj->ang;
                rotB->z  = 0;
                func_020accac(mtxA_va, obj_va + 0xb0u, rotB_va, scale_va);
                obj->slot[i] = func_02015138(0xf5u, 0u, mtxA_va);
            }
            set_ang(obj->slot[i], ang);
            ang = (u16)(ang + step);
            model_ang0(obj->slot[i]);
            DS_FIELD_R(u32, obj->slot[i], 0x8) &= ~0x1000000u;
            DS_VCALL(obj->slot[i], 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj->slot[i], 0x8a, 1, 1, 0);
            DS_FIELD_R(u16, obj->slot[i], 0x210) |= 1u;
        }
        DS_FIELD_W(u8, obj_va, 0x1bc, 1);
        DS_FIELD_R(u32, obj_va, 0x8) &= ~1u;
        func_02001990(obj_va, 0);
        ds_stack_restore(sp_mark);
    } else {
        DS_FIELD_W(u8, obj_va, 0x1bc, 0);
    }
    DS_FIELD_R(u32, obj_va, 0x8) &= ~0x1000000u;
    return obj_va;
}
