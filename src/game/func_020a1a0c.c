/* Converted from lsw2-cpp (func_020a1a0c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u16 v;} Ang;

typedef struct {
    u8 pad0[0xca];
    u16 yaw;} Src;

typedef struct {
    u8 pad0[0x28];
    Vec3 pos;
    u8 pad1[0x49 - 0x34];
    u8 f49;
    u8 pad2[0x1fc - 0x4a];
    ds_ptr src;
    u8 pad3[0x264 - 0x200];
    Vec3 off;} Obj;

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

static inline u16 ang_add(u16 a, Ang b) {
    return a + b.v;
}

static inline u16 ang_add_k(u16 a, u16 k) {
    return ang_add(a, (Ang){k});
}

void func_020a1a0c(ds_ptr obj_va) {
    ds_ptr mark;
    ds_ptr base_va;
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    Vec3 *base;
    Vec3 np;
    s32 s;
    s32 c;
    s32 x;
    s32 z;
    s32 nx;
    s32 t;
    u16 ang;

    mark = ds_stack_mark();
    base_va = ds_stack_alloc(sizeof(Vec3));
    base = DS_PTR(Vec3, base_va);
    base->x = 0;
    base->y = 0;
    base->z = 0;
    func_020aa794(obj_va, base_va);
    ang = ang_add_k(DS_FIELD_R(u16, obj->src, 0xca), 0x8000);
    x = obj->off.x;
    z = obj->off.z;
    s = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32) (ang >> 4) * 4u);
    c = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32) (ang >> 4) * 4u + 2u);
    np.y = base->y + obj->off.y;
    t = (s32) (((s64) z * s + 0x800) >> 12);
    nx = (s32) (((s64) x * c + 0x800) >> 12);
    nx += t;
    t = (s32) (((s64) x * s + 0x800) >> 12);
    t = (s32) (((s64) z * c + 0x800) >> 12) - t;
    np.x = base->x + nx;
    np.z = base->z + t;
    if (vec_ne(&obj->pos, &np)) {
        vec_set(&obj->pos, &np);
        obj->f49 = 1;
    }
    func_020a9634(obj_va, (ds_ptr) (obj_va + (u32) 0x28));
    ds_stack_restore(mark);
}
