/* Converted from lsw2-cpp (func_02048fd4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} V3;

typedef struct {
    u8 pad0[8];
    u32 flags;
    u8 pad1[0xb0 - 0xc];
    V3 pos;
    u8 pad2[0xca - 0xbc];
    u16 ang;} Actor;

typedef struct {
    ds_ptr obj;
    s32 active;
    u8 dir;} Slot;

typedef struct {
    ds_ptr actor;
    u8 pad[4];
    Slot slots[8];
    u8 count;} Group;

typedef struct {
    u8 pad0[4];
    ds_ptr actor;
    u8 pad1[0x34 - 8];
    ds_ptr group;} Self;

typedef struct {
    u8 v[2][2];} DirTable;

/* 2x2 direction lookup, indexed [row][col] by the signs of the rotated offset. */
enum {
    FX_SHIFT = 12,
    FX_HALF  = 0x800
};

typedef enum {
    NO,
    YES
} Bool;

void func_02048fd4(ds_ptr self_va, s32 arg1) {
    Self *self = (self_va != 0u) ? DS_PTR(Self, self_va) : NULL;
    Group *gp;
    Slot *slot;
    Actor *ac;
    Actor *a;
    Actor *b;
    ds_ptr g;
    ds_ptr obj;
    Bool flag;
    u16 idx;
    s32 s;
    s32 c;
    s32 dz;
    s32 dx;
    s64 zs;
    s64 xc;
    s64 xs;
    s64 zc;
    s32 row;
    s32 col;
    DirTable tab;

    g = func_0205e80c(0x6c, 3, 4);
    if (g != 0u) {
        g = func_0204a02c(g, self->actor, arg1);
    }
    self->group = g;
    gp          = DS_PTR(Group, g);
    slot        = &gp->slots[gp->count];
    obj         = func_0205e80c(0x1d4, 0, 4);
    if (obj != 0u) {
        ac   = DS_PTR(Actor, self->actor);
        flag = (ac->flags & 0x80000000) ? NO : YES;
        obj  = func_02001a78(obj, 0x2d, flag);
    }
    slot->obj = obj;
    /* Offset from the group actor to self->actor, rotated by minus the group actor's angle (fx 20.12, rounded). */
    a   = DS_PTR(Actor, DS_FIELD_R(ds_ptr, g, 0));
    b   = DS_PTR(Actor, self->actor);
    idx = -a->ang;
    /* ARM: asr #4; lsl r2,r0,#1; add r0,r2,#1; lsl r2,r2,#1;
     *            lsl r0,r0,#1; ldrsh from [r1,r2] and [r1,r0].
     * Keep the two separate lsl #1 shifts instead of a folded << 2. */
    {
        s32 k       = (s32) (idx >> 4);
        s32 sin_off = (k << 1) << 1;
        s32 cos_off = ((k << 1) + 1) << 1;

        s = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32) sin_off);
        c = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32) cos_off);
    }
    dz  = b->pos.z;
    dz -= a->pos.z;
    dx = b->pos.x;
    dx -= a->pos.x;
    zs           = (s64) dz * s;
    zs           = (zs + FX_HALF) >> FX_SHIFT;
    xc           = (s64) dx * c;
    xc           = (xc + FX_HALF) >> FX_SHIFT;
    xs           = (s64) dx * s;
    zc           = (s64) dz * c;
    tab          = DS_GLOBAL(DirTable, data_020ed4e8);
    xs           = (xs + FX_HALF) >> FX_SHIFT;
    zc           = (zc + FX_HALF) >> FX_SHIFT;
    row          = (s32) zc - (s32) xs >= 0 ? 1 : 0;
    col          = (s32) xc + (s32) zs >= 0 ? 1 : 0;
    slot->dir    = tab.v[row][col];
    slot->active = 1;
    gp->count++;
    func_020b95bc(0x3f, self->actor);
}
