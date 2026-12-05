/* Converted from lsw2-cpp (func_0200d4c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    ds_ptr vptr;
    s32 p0;
    s32 p1;
    s32 p2;
    s32 f10;
    s32 a0;
    s32 a1;
    s32 a2;
    s32 sum;
    u8 f24[4];
    s32 b0;
    s32 b1;
    s32 b2;} Obj;

typedef struct {
    s32 f0;
    s32 x;
    s32 y;
    s32 z;
    s32 f10;
    u8 pad[4];
    u8 f18[1];} Src;

typedef struct {
    s32 xmin, xmax;
    s32 ymin, ymax;
    s32 zmin, zmax;} Box;

typedef struct {
    s32 a;
    s32 b;} Res;

typedef struct {
    u8 pad[0x384];
    s32 v;} Inner;
typedef struct {
    u8 pad[0x68];
    ds_ptr in;} Glob;

/* vec_sub/vec_set/hv_make/hv_set are kept unchanged in name, count and flow;
 * only their operands become ds_ptr (32-bit DS addresses). */
static inline void vec_sub(ds_ptr out, ds_ptr a, ds_ptr b) {
    s32 z  = DS_FIELD_R(s32, a, 8) - DS_FIELD_R(s32, b, 8);
    s32 y  = DS_FIELD_R(s32, a, 4) - DS_FIELD_R(s32, b, 4);
    s32 x  = DS_FIELD_R(s32, a, 0) - DS_FIELD_R(s32, b, 0);
    DS_FIELD_W(s32, out, 0, x);
    DS_FIELD_W(s32, out, 4, y);
    DS_FIELD_W(s32, out, 8, z);
}

static inline void vec_set(ds_ptr d, ds_ptr s) {
    if (d != s) {
        DS_FIELD_W(s32, d, 0, DS_FIELD_R(s32, s, 0));
        DS_FIELD_W(s32, d, 4, DS_FIELD_R(s32, s, 4));
        DS_FIELD_W(s32, d, 8, DS_FIELD_R(s32, s, 8));
    }
}

/* One halfword wrapped in a struct; the field at +0x1d8 has this type. */
typedef struct {
    u16 v;} HV;
typedef struct {
    u8 pad0[8];
    u32 flags;
    u8 pad1[0x54];
    Vec3 v60;
    u8 pad2[0x44];
    Vec3 vb0;
    u8 pad3[0x1c2 - 0xbc];
    u8 f1c2;
    u8 pad4[5];
    s32 f1c8;
    Vec3 v1cc;
    HV f1d8;} Ent;

enum {
    FLAG_20     = 0x20,   /* bit of Ent.flags cleared on both update paths */
    SHAPE_F25   = 5,      /* byte stored at shape+0x25 after the second vptr */
    RES_B_LIMIT = 0x2000, /* func_01ff9188 result word 1 at or above this: no update */
};

static inline HV hv_make(u16 v) {
    HV r;
    r.v = v;
    return r;
}
static inline void hv_set(ds_ptr d, HV s) {
    DS_FIELD_W(u16, d, 0, s.v);
}

/* Build a box from the object at e+0x20 and the vector arg1, pass it to
 * func_01ff9188 and, unless its result word 1 is >= RES_B_LIMIT, update e.
 *
 * - func_02010af0(e) runs first.
 * - part = the object at e+0x20; its vector at +4 is pos, its vector at +0x14
 *   is the box half extent.
 * - flat = arg1 with y replaced by pos.y (func_0200d6d0); delta = pos - flat;
 *   center = pos - delta.
 * - shape: a local object given vptr DS_ADDR(data_020fcd18), then DS_ADDR(data_020fe438),
 *   with center at +4 and the half extent set by func_0204c594 from part+0x14.
 * - bounds: zeroed, then filled by func_0204c6e8 as centre -/+ half extent per
 *   axis (x min, x max, y min, y max, z min, z max).
 * - func_01ff9188(DS_GLOBAL(Glob, data_0210930c)->+0x68->+0x384, &bounds, &delta).
 * - If the byte at +0x1c2 is set: clear FLAG_20 and call func_0200cef4(e).
 *   Otherwise set +0x1c8 = 1, copy vb0 into v1cc, zero the halfword at +0x1d8,
 *   copy DS_ADDR(data_020ff9b4) into v60 and clear FLAG_20.
 */
void func_0200d4c8(ds_ptr e, ds_ptr arg1) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr flat_va = ds_stack_alloc(12u);
    ds_ptr delta_va = ds_stack_alloc(12u);
    ds_ptr center_va = ds_stack_alloc(12u);
    ds_ptr shape_va = ds_stack_alloc((u32)sizeof(Obj));
    ds_ptr bounds_va = ds_stack_alloc((u32)sizeof(Box));
    ds_ptr res_va = ds_stack_alloc((u32)sizeof(Res));
    ds_ptr part;
    ds_ptr in_va;
    s32 *w;

    func_02010af0(e);
    part = DS_FIELD_R(ds_ptr, e, 0x20);
    func_0200d6d0((s32)flat_va, (s32)arg1, DS_FIELD_R(s32, part, 8));
    vec_sub(delta_va, part + 4, flat_va);
    vec_sub(center_va, part + 4, delta_va);

    DS_FIELD_W(ds_ptr, shape_va, 0, DS_ADDR(data_020fcd18));
    DS_FIELD_W(s32, shape_va, 4, DS_FIELD_R(s32, center_va, 0));
    DS_FIELD_W(s32, shape_va, 8, DS_FIELD_R(s32, center_va, 4));
    DS_FIELD_W(s32, shape_va, 0xC, DS_FIELD_R(s32, center_va, 8));
    DS_FIELD_W(s32, shape_va, 0x10, 0);
    DS_FIELD_W(s32, shape_va, 0x14, 0);
    DS_FIELD_W(s32, shape_va, 0x18, 0);
    DS_FIELD_W(s32, shape_va, 0x1C, 0);
    DS_FIELD_W(s32, shape_va, 0x20, 0);
    func_0200af88(shape_va + 0x24u, -1);
    DS_FIELD_W(ds_ptr, shape_va, 0, DS_ADDR(data_020fe438));
    DS_FIELD_W(u8, shape_va, 0x26, 0);
    DS_FIELD_W(s32, shape_va, 0x28, 0);
    DS_FIELD_W(s32, shape_va, 0x2C, 0);
    DS_FIELD_W(s32, shape_va, 0x30, 0);
    DS_FIELD_W(u8, shape_va, 0x25, SHAPE_F25);
    func_0204c594(shape_va, part + 0x14u);
    w = DS_PTR(s32, bounds_va);
    do {
        *w++ = 0;
    } while (w < DS_PTR(s32, bounds_va + (u32)sizeof(Box)));
    func_0204c6e8(bounds_va, shape_va);
    in_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u);
    func_01ff9188(res_va, DS_FIELD_R(s32, in_va, 0x384u), bounds_va, delta_va);
    if (DS_FIELD_R(s32, res_va, 4) >= RES_B_LIMIT) {
        ds_stack_restore(mark);
        return;
    }
    if (DS_FIELD_R(u8, e, 0x1c2u) != 0) {
        DS_FIELD_W(u32, e, 8, DS_FIELD_R(u32, e, 8) & ~(u32) FLAG_20);
        func_0200cef4(e);
        ds_stack_restore(mark);
        return;
    }
    DS_FIELD_W(u32, e, 0x1c8u, 1u);
    {
        ds_ptr src = e + 0xb0u;   /* &e->vb0 */
        vec_set(e + 0x1ccu, src);
    }
    hv_set(e + 0x1d8u, hv_make(0));
    vec_set(e + 0x60u, DS_ADDR(data_020ff9b4));
    DS_FIELD_W(u32, e, 8, DS_FIELD_R(u32, e, 8) & ~(u32) FLAG_20);
    ds_stack_restore(mark);
}
