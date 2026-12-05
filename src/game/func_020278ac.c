/* Converted from lsw2-cpp (func_020278ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Puts an on-stack probe object (vtable DS_GLOBAL(s32, data_020fcd18), then DS_GLOBAL(s32, data_020fe4a8)) at
 * arg1->pos + radius * (sin, 0, cos) of arg1->yaw, where radius = 0.3 * 10.0 = 3.0 (fx32, rounded FX_Mul)
 * and sin/cos come from the s16 pair table DS_ADDR(data_020f88c4) at index yaw >> 4. func_0204f760 gives it
 * range 10.0 and func_0204f53c fills its box; the lists that func_020555c4 yields for DS_GLOBAL(s32, data_021094ac) and
 * that box are walked, and every object other than arg1 whose shape passes func_01ff84bc(&o, shape)
 * adds its shape position to a sum. With no hits the function returns. Otherwise the sum is divided by
 * the hit count, func_0201807c gives the angle from arg1 to that point, and arg0->v becomes +0x71c or
 * -0x71c (about +/-10 degrees) by the sign of that angle minus arg1->yaw. With reach = 2 * 10.0 and
 * dist = max(reach - |point - arg1->pos|, 0) (64-bit hardware square root, rounded),
 * arg0->f4 = (dist^2 * (75.0 / reach^2) in fx32) >> 12, plus 25. What arg0, f4 and the probe
 * object are is not established here. */
typedef struct {
    u16 v;} Ang;

typedef struct {
    Ang v;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;} Key;

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u8 pad0[0x20];
    ds_ptr shape;} Ent;

typedef struct {
    u8 pad0[0x4];
    s32 x;
    s32 y;
    s32 z;} Shape;

typedef struct {
    u8 pad0[0xb0];
    Vec3 pos;
    u8 padbc[0xca - 0xbc];
    Ang yaw;} Target;

typedef struct {
    s32 v;} Scalar;

typedef struct {
    ds_ptr vptr;
    Vec3 pos;
    s32 f10;
    s32 a0;
    s32 a1;
    s32 a2;
    s32 sum;
    u8 f24[4];
    s16 h0;
    s16 h1;
    s16 h2;
    s32 w;} Obj;

typedef struct {
    s32 v[6];} Box;

typedef struct {
    s32 w[6];} Iter;

typedef struct Link {
    ds_ptr obj;
    ds_ptr next;} Link;

enum {
    REG_SQRTCNT       = 0x040002b0,
    REG_SQRT_RESULT   = 0x040002b4,
    REG_SQRT_PARAM    = 0x040002b8,
    SQRT_MODE_64      = 1,
    MATH_BUSY         = 0x8000,
    FX_SHIFT          = 12,
    FX_HALF           = 0x800,
    ANGLE_INDEX_SHIFT = 4
};
enum {
    RANGE       = 0xa000,
    REACH_SCALE = 0x2000,
    TURN_POS    = 0x71c,
    TURN_NEG    = 0xf8e4,
    F4_SPAN     = 0x4b000,
    F4_BASE     = 0x19
};

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + FX_HALF) >> FX_SHIFT);
}

static inline void vec_div_b(Vec3 *v, Scalar s) {
    {
        Scalar t = s;
        v->x     = FX_Div(v->x, t.v);
    }
    {
        Scalar t = s;
        v->y     = FX_Div(v->y, t.v);
    }
    {
        Scalar t = s;
        v->z     = FX_Div(v->z, t.v);
    }
}

static inline s16 ang_diff(u16 a, Ang b) {
    return (s16) (u16) (a - b.v);
}

static inline void key_turn3(Key *k, Ang a) {
    Ang t  = a;
    k->v.v = t.v;
}

void func_020278ac(ds_ptr arg0_va, ds_ptr arg1_va) {
    Key *arg0 = (arg0_va != 0u) ? DS_PTR(Key, arg0_va) : NULL;
    Target *arg1 = (arg1_va != 0u) ? DS_PTR(Target, arg1_va) : NULL;
    Scalar range;
    s32 scale;
    s32 radius;
    int x, y, z;
    s32 count;
    Scalar div;
    s32 reach;
    s32 dist;
    s64 dist_sq;
    ds_ptr mark;
    ds_ptr scale_va;
    ds_ptr o_va;
    ds_ptr box_va;
    ds_ptr it_va;
    ds_ptr sum_va;
    ds_ptr ang_va;
    ds_ptr n;
    ds_ptr e;
    ds_ptr shape;
    s32 *zp;

    /* Locals whose addresses are passed as ds_ptr/s32 to game functions live
     * in the DS scratch stack; restore before every return. */
    mark    = ds_stack_mark();
    scale_va = ds_stack_alloc((u32)sizeof(s32));
    o_va    = ds_stack_alloc((u32)sizeof(Obj));
    box_va  = ds_stack_alloc((u32)sizeof(Box));
    it_va   = ds_stack_alloc((u32)sizeof(Iter));
    sum_va  = ds_stack_alloc((u32)sizeof(Vec3));
    ang_va  = ds_stack_alloc((u32)sizeof(Ang));

    range.v = RANGE;
    func_0202732c(arg0_va);
    func_02007f24(scale_va, 0.3);
    scale   = *DS_PTR(s32, scale_va);
    radius  = fx_mul(scale, range.v);
    x       = fx_mul(radius, DS_PTR(s16, DS_ADDR(data_020f88c4))[(arg1->yaw.v >> ANGLE_INDEX_SHIFT) * 2]);
    z       = fx_mul(radius, DS_PTR(s16, DS_ADDR(data_020f88c4))[(arg1->yaw.v >> ANGLE_INDEX_SHIFT) * 2 + 1]);
    z       = arg1->pos.z + z;
    y       = arg1->pos.y;
    x       = arg1->pos.x + x;
    DS_PTR(Obj, o_va)->vptr  = DS_ADDR(data_020fcd18);
    DS_PTR(Obj, o_va)->pos.x = x;
    DS_PTR(Obj, o_va)->pos.y = y;
    DS_PTR(Obj, o_va)->pos.z = z;
    DS_PTR(Obj, o_va)->f10   = 0;
    DS_PTR(Obj, o_va)->a0    = 0;
    DS_PTR(Obj, o_va)->a1    = 0;
    DS_PTR(Obj, o_va)->a2    = 0;
    DS_PTR(Obj, o_va)->sum   = 0;
    func_0200af88(o_va + 0x24, DS_PTR(Obj, o_va)->sum - 1);
    DS_PTR(Obj, o_va)->f24[2] = 0;
    DS_PTR(Obj, o_va)->vptr   = DS_ADDR(data_020fe4a8);
    DS_PTR(Obj, o_va)->h0     = 0;
    DS_PTR(Obj, o_va)->h1     = 0;
    DS_PTR(Obj, o_va)->h2     = 0;
    DS_PTR(Obj, o_va)->w      = 0;
    DS_PTR(Obj, o_va)->f24[1] = 0;
    func_0204f760((s32)o_va, range.v);

    zp = DS_PTR(s32, box_va);
    do {
        *zp++ = 0;
    } while (zp < DS_PTR(s32, box_va) + 6);
    DS_PTR(Vec3, sum_va)->x = 0;
    DS_PTR(Vec3, sum_va)->y = 0;
    DS_PTR(Vec3, sum_va)->z = 0;
    count = 0;
    func_0204f53c(o_va, box_va);
    func_020555c4(it_va, (s32)DS_ADDR(data_021094ac), box_va);
    while (!func_02055684(it_va)) {
        for (n = (ds_ptr) func_02055660(it_va); n != 0; n = DS_FIELD_R(ds_ptr, n, 4)) {
            e     = DS_FIELD_R(ds_ptr, n, 0);
            shape = DS_FIELD_R(ds_ptr, e, 0x20);
            if (e != arg1_va && shape != 0 && func_01ff84bc(o_va, shape)) {
                DS_PTR(Vec3, sum_va)->x += DS_FIELD_R(s32, shape, 4);
                DS_PTR(Vec3, sum_va)->y += DS_FIELD_R(s32, shape, 8);
                DS_PTR(Vec3, sum_va)->z += DS_FIELD_R(s32, shape, 0xc);
                count++;
            }
        }
        func_02055630(it_va);
    }
    if (count <= 0) {
        ds_stack_restore(mark);
        return;
    }
    div.v = count << FX_SHIFT;
    vec_div_b(DS_PTR(Vec3, sum_va), div);
    func_0201807c((s32)ang_va, (s32)arg1_va, sum_va, 0);
    if (ang_diff(DS_PTR(Ang, ang_va)->v, arg1->yaw) < 0) {
        Ang step;
        step.v = TURN_POS;
        key_turn3(arg0, step);
    } else {
        Ang step;
        step.v = TURN_NEG;
        key_turn3(arg0, step);
    }
    reach   = fx_mul(range.v, REACH_SCALE);
    dist_sq = (s64) (DS_PTR(Vec3, sum_va)->x - arg1->pos.x) * (DS_PTR(Vec3, sum_va)->x - arg1->pos.x) +
              (s64) (DS_PTR(Vec3, sum_va)->y - arg1->pos.y) * (DS_PTR(Vec3, sum_va)->y - arg1->pos.y) +
              (s64) (DS_PTR(Vec3, sum_va)->z - arg1->pos.z) * (DS_PTR(Vec3, sum_va)->z - arg1->pos.z);
    DS_MMIO_W16(REG_SQRTCNT, SQRT_MODE_64);
    DS_MMIO_W64(REG_SQRT_PARAM, (u64)(dist_sq << 2));
    while (DS_MMIO_R16(REG_SQRTCNT) & MATH_BUSY) {
    }
    dist = reach - (((s32) DS_MMIO_R32(REG_SQRT_RESULT) + 1) >> 1);
    if (dist < 0) {
        dist = 0;
    }
    arg0->f4 = (fx_mul(fx_mul(dist, dist), FX_Div(F4_SPAN, fx_mul(reach, reach))) >> FX_SHIFT) + F4_BASE;
    ds_stack_restore(mark);
}
