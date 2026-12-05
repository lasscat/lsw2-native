/* Converted from lsw2-cpp (func_02005698) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    s32 m[18];} Mtx;

enum {
    SPAWN_SIZE = 0x1e0,
    SPAWN_KIND = 0x1f3,
    FX_ONE     = 0x1000,
};

static inline void vec_xyz(Vec3 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

// Creates an object (func_0205e80c alloc, SPAWN_SIZE bytes) and, if non-null,
// builds a transform from the source position (self+0x30 -> +4..+0xc), the
// actor's rotation (self+0xc8) and unit scale, and constructs it with
// func_0200cb48. Field 0x1bc comes from virtual slot 0x8 unless the actor's
// halfword at 0xc is 1 (then byte 0x5da, and 0x1c0 is set). The object's
// position is set to (0, 1.0, 1.4) in 20.12 fixed point (func_02007f24 =
// double * 4096), rotated about Y by angle self+0xca via the sin/cos table,
// then func_0200d4c8 is called with self+0xb0.
ds_ptr func_02005698(ds_ptr self) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr src = DS_FIELD_R(ds_ptr, self, 0x30);
    ds_ptr pos_va = ds_stack_alloc(sizeof(Vec3));
    Vec3 *pos = DS_PTR(Vec3, pos_va);
    ds_ptr scale_va = ds_stack_alloc(sizeof(Vec3));
    Vec3 *scale = DS_PTR(Vec3, scale_va);
    ds_ptr mtx_va = ds_stack_alloc(sizeof(Mtx));
    ds_ptr oz_va = ds_stack_alloc(sizeof(s32));
    s32 *offset_z = DS_PTR(s32, oz_va);
    ds_ptr oy_va = ds_stack_alloc(sizeof(s32));
    s32 *offset_y = DS_PTR(s32, oy_va);
    ds_ptr v_va = ds_stack_alloc(sizeof(Vec3));
    Vec3 *v = DS_PTR(Vec3, v_va);
    ds_ptr ent;
    s32 sin_a, cos_a, x, z;
    s32 nx, t;
    u16 ang;

    pos->x = DS_FIELD_R(s32, src, 4);
    pos->y = DS_FIELD_R(s32, src, 8);
    pos->z = DS_FIELD_R(s32, src, 0xc);
    ent = func_0205e80c(SPAWN_SIZE, 3, 4);
    if (ent != 0) {
        scale->x = FX_ONE;
        scale->y = FX_ONE;
        scale->z = FX_ONE;
        func_020accac(mtx_va, pos_va, self + 0xc8, scale_va);
        ent = func_0200cb48(ent, SPAWN_KIND, 0, mtx_va);
    }
    if (DS_FIELD_R(u16, self, 0xc) != 1) {
        DS_FIELD_W(s32, ent, 0x1bc, DS_VCALL(self, 0x08u, s32 (*)(ds_ptr), self));
    } else {
        DS_FIELD_W(u8, ent, 0x1c0, 1);
        DS_FIELD_W(s32, ent, 0x1bc, DS_FIELD_R(u8, self, 0x5da));
    }
    func_02007f24(oz_va, 1.4);
    func_02007f24(oy_va, 1.0);
    vec_xyz(v, 0, *offset_y, *offset_z);
    if (ent + 0x60 != v_va) {
        DS_FIELD_W(s32, ent, 0x60, v->x);
        DS_FIELD_W(s32, ent, 0x64, v->y);
        DS_FIELD_W(s32, ent, 0x68, v->z);
    }
    ang = DS_FIELD_R(u16, self, 0xca);
    {
        const s16 *table = DS_PTR(s16, DS_ADDR(data_020f88c4));
        sin_a = table[(ang >> 4) * 2];
        cos_a = table[(ang >> 4) * 2 + 1];
    }
    x = DS_FIELD_R(s32, ent, 0x60);
    z = DS_FIELD_R(s32, ent, 0x68);
    t = (s32)(((s64)z * sin_a + 0x800) >> 12);
    nx = (s32)(((s64)x * cos_a + 0x800) >> 12);
    nx += t;
    t = (s32)(((s64)x * sin_a + 0x800) >> 12);
    t = (s32)(((s64)z * cos_a + 0x800) >> 12) - t;
    DS_FIELD_W(s32, ent, 0x60, nx);
    DS_FIELD_W(s32, ent, 0x68, t);
    func_0200d4c8(ent, self + 0xb0);
    ds_stack_restore(mark);
    return ent;
}
