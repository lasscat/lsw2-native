/* Converted from lsw2-cpp (func_02022138) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

typedef struct {
    s32 x, y, z;} Vec3;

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

ds_ptr func_02022138(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform) {
    ds_ptr p148;
    s32 n;
    s32 half;
    ds_ptr sp_mark;
    ds_ptr rot_va;
    ds_ptr scale_va;
    ds_ptr out_va;
    ds_ptr o;
    ds_ptr o2;
    Vec3 *src;
    Vec3 *dst;

    func_02011384(obj, kind, flags, (s32)transform);
    DS_FIELD_W(ds_ptr, obj, 0, DS_ADDR(data_020fd7a8));
    DS_FIELD_W(u32, obj, 0x22c, 0);
    DS_FIELD_W(u16, obj, 0x1be, 2);
    DS_FIELD_W(u8, obj, 0x1bc, 1);
    DS_FIELD_W(u32, obj, 0x220, 0);
    DS_FIELD_W(u32, obj, 0x224, 0);
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8b, 0, 1, 0);
    DS_FIELD_W(u16, obj, 0x14e, (u16)(DS_FIELD_R(u16, obj, 0x14e) & ~1u));
    p148                          = DS_FIELD_R(ds_ptr, obj, 0x148);
    n                             = p148 != 0u ? (s32) (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, p148, 8), 4) << 12) : 0;
    n                             = (n >> 12) - 1;
    half                          = n / 2;
    DS_FIELD_W(s32, obj, 0x21c, n);
    DS_FIELD_W(s32, obj, 0x234, half);
    DS_FIELD_W(s32, obj, 0x218, half);
    func_0209f948(obj + 0xd4u, half << 12);

    sp_mark = ds_stack_mark();
    rot_va = ds_stack_alloc(8u);
    scale_va = ds_stack_alloc(12u);
    out_va = ds_stack_alloc(0x48u);

    DS_FIELD_W(s32, scale_va, 0, 0x1000);
    DS_FIELD_W(s32, scale_va, 4, 0x1000);
    DS_FIELD_W(s32, scale_va, 8, 0x1000);
    DS_FIELD_W(s16, rot_va, 0, 0);
    DS_FIELD_W(s16, rot_va, 2, DS_FIELD_R(s16, obj, 0xca));
    DS_FIELD_W(s16, rot_va, 4, 0);
    func_020accac(out_va, obj + 0xb0u, rot_va, scale_va);
    o = func_02015138(0x14au, 0u, out_va);
    ds_stack_restore(sp_mark);

    DS_FIELD_W(ds_ptr, obj, 0x230, o);
    src = DS_PTR(Vec3, obj + 0xb0u);
    dst = DS_PTR(Vec3, o + 0xb0u);
    if (vec_ne(dst, src)) {
        vec_set(dst, src);
        DS_FIELD_W(u8, o, 0xd1, 1);
    }
    o2 = DS_FIELD_R(ds_ptr, obj, 0x230);
    DS_VCALL(o2, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), o2, 0x56, 0, 1, 0);
    o2 = DS_FIELD_R(ds_ptr, obj, 0x230);
    DS_VCALL(o2, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), o2, 0x8b, 0, 1, 0);
    o2 = DS_FIELD_R(ds_ptr, obj, 0x230);
    DS_FIELD_W(u16, o2, 0x14e, (u16)(DS_FIELD_R(u16, o2, 0x14e) & ~1u));
    func_0209f948(DS_FIELD_R(ds_ptr, obj, 0x230) + 0xd4u, DS_FIELD_R(s32, obj, 0x218) << 12);
    func_020223a0(obj);
    return obj;
}
