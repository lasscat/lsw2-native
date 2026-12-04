/* Converted from lsw2-cpp (func_0205639c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u8 pad0[0xB0];
    Vec3 pos;
    u8 pad1[0xCA - 0xBC];
    u16 angle;
    u8 pad2[0xD0 - 0xCC];
    u8 angleDirty;
    u8 posDirty;} Obj;

typedef struct {
    u16 v;} Ang;

typedef struct {
    u8 pad[0x68];
    ds_ptr f68;} Global;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline int vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

void func_0205639c(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = DS_PTR(u8, arg1_va);
    ds_ptr mark;
    ds_ptr a_va;
    ds_ptr pos_va;
    Vec3 *pos;
    Ang a;
    Ang b;
    ds_ptr obj_va;
    Obj *obj;
    s32 idx;
    s32 t;

    obj_va = func_02067080(arg0, arg1[0], arg1[1]);
    if (obj_va == 0) {
        return;
    }
    obj = DS_PTR(Obj, obj_va);
    idx = arg1[2];
    t   = func_020906ec(DS_GLOBAL(Global, data_0210930c).f68, idx);
    t   = func_02062a7c(0, t);

    mark   = ds_stack_mark();
    pos_va = ds_stack_alloc(0xC);
    a_va   = ds_stack_alloc(2);
    pos = DS_PTR(Vec3, pos_va);
    func_020906a8(pos_va, DS_GLOBAL(Global, data_0210930c).f68, idx, t);
    if (vec_ne(&obj->pos, pos)) {
        vec_set(&obj->pos, pos);
        obj->posDirty = 1;
    }

    func_02098440(a_va, arg1[3]);
    a.v = DS_FIELD_R(u16, a_va, 0);
    b = a; // FAKE: dead stack copy of the angle; reproduces the strh [sp] before the compare
    if (obj->angle != b.v) {
        obj->angle      = b.v;
        obj->angleDirty = 1;
    }
    ds_stack_restore(mark);
}
