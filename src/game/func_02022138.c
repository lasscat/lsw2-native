/* Converted from lsw2-cpp (func_02022138) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

typedef struct {
    s32 v;} UnkVal;

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    u8 pad0[0xb0];
    Vec3 pos;} Obj;

typedef struct {
    s16 x, y, z;} Vec3s;

static inline s32 vec_ne(const Vec3 *a, const Vec3 *b) {
    s32 r;
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

ds_ptr func_02022138(ds_ptr self) {
    u32 p148;
    s32 n;
    s32 half;
    UnkVal a;
    Vec3s rot;
    UnkVal b;
    Vec3 scale;
    u8 out[0x48];
    void *o;
    void *o2;
    Vec3 *src;

    func_02011384(self);
    DS_FIELD_W(ds_ptr, self, 0, DS_ADDR(data_020fd7a8));
    DS_FIELD_W(u32, self, 0x22c, 0);
    DS_FIELD_W(u16, self, 0x1be, 2);
    DS_FIELD_W(u8, self, 0x1bc, 1);
    DS_FIELD_W(u32, self, 0x220, 0);
    DS_FIELD_W(u32, self, 0x224, 0);
    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x56, 0, 1, 0);
    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8b, 0, 1, 0);
    DS_FIELD_W(u16, self, 0x14e, DS_FIELD_R(u16, self, 0x14e) & ~1);
    p148                          = DS_FIELD_R(u32, self, 0x148);
    n                             = p148 != 0 ? (s32) (DS_FIELD_R(u16, DS_FIELD_R(u32, p148, 8), 4) << 12) : 0;
    n                             = (n >> 12) - 1;
    half                          = n / 2;
    DS_FIELD_W(s32, self, 0x21c, n);
    DS_FIELD_W(s32, self, 0x234, half);
    DS_FIELD_W(s32, self, 0x218, half);
    a.v                           = half << 12;
    func_0209f948(self + 0xd4, a);
    scale.x = 0x1000;
    scale.y = 0x1000;
    scale.z = 0x1000;
    rot.x   = 0;
    rot.y   = DS_FIELD_R(u16, self, 0xca);
    rot.z   = 0;
    func_020accac(out, (Vec3 *) (self + 0xb0), &rot, &scale);
    o                               = func_02015138(0x14a, 0, out);
    DS_FIELD_W(ds_ptr, self, 0x230, o);
    src                             = &((Obj *) self)->pos;
    if (vec_ne(&((Obj *) o)->pos, src)) {
        vec_set(&((Obj *) o)->pos, src);
        DS_FIELD_W(u8, o, 0xd1, 1);
    }
    DS_FIELD_R(ds_ptr, self, 0x230)->action(0x56, 0, 1, 0);
    DS_FIELD_R(ds_ptr, self, 0x230)->action(0x8b, 0, 1, 0);
    o2                          = DS_FIELD_R(ds_ptr, self, 0x230);
    DS_FIELD_W(u16, o2, 0x14e, DS_FIELD_R(u16, o2, 0x14e) & ~1);
    b.v                         = DS_FIELD_R(s32, self, 0x218) << 12;
    func_0209f948((u8 *) DS_FIELD_R(ds_ptr, self, 0x230) + 0xd4, b);
    func_020223a0(self);
    return self;
}
