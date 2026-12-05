/* Converted from lsw2-cpp (func_020470e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

/* Byte offsets recovered from the ARM accesses. */
#define OWNER_INNER    0x4u
#define INNER_F40      0x40u
#define INNER_F64      0x64u
#define INNER_TARGET_X 0xb0u
#define INNER_TARGET_Y 0xb4u
#define INNER_TARGET_Z 0xb8u
#define INNER_F6C3     0x6c3u
#define CHILD_POS_X    0x24u
#define CHILD_POS_Y    0x28u
#define CHILD_POS_Z    0x2cu
#define CHILD_F45      0x45u
#define CHILD_F384     0x384u
#define ID_ENTRY_STRIDE 0x24u

/* fx32 constants (20.12 fixed point, see fxmul's >> 12). */
enum {
    FX32_2_0 = 0x2000,
    FX32_MINUS_5_0 = -0x5000
};

static inline s32 fxmulf(s32 a, s32 b) {
    return (s32) (((s64) a * (s64) b + 0x800) >> 12);
}

static inline s32 fxmul(s32 a, s32 b) {
    return (s32) (((s64) a * (s64) b + 0x800) >> 12);
}

/* ARM compares x, then y, then z; vec_set guards d != s. */
static inline int vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

/*
 * arg1 != 0: inner->f64 = 1.55 in fx32 (func_02007f24 writes a double as fx32).
 * If inner->f40 is set, a 0x3a0-byte child is allocated and initialised, then
 * given an id from data_020f6bae or (for f6c3 == 0x17) one of six ids from
 * data_020ed2dc selected by func_02062a7c(0, 5). It is placed at inner->target
 * raised by 2.0 in y, then func_020bc4cc(child, 1) and bit 31 of f384 are set.
 * arg1 == 0: a negative inner->f64 is scaled by 1.75 and clamped from below
 * to 2.0 * -5.0 (-10.0).
 */
void func_020470e4(ds_ptr self_va, s32 arg1) {
    ds_ptr mark;
    ds_ptr frame;
    ds_ptr v_ptr;
    ds_ptr a_ptr;
    ds_ptr b_ptr;
    ds_ptr d_ptr;
    ds_ptr p_ptr;
    ds_ptr tab;
    ds_ptr inner;
    ds_ptr c;
    u32 i;
    s32 id;
    s32 lim;

    mark  = ds_stack_mark();
    frame = ds_stack_alloc(0x2c);
    v_ptr = frame + 0x10u;
    a_ptr = frame + 0x0u;
    b_ptr = frame + 0x8u;
    d_ptr = frame + 0x4u;
    p_ptr = frame + 0x14u;
    tab   = frame + 0x20u;
    inner = DS_FIELD_R(ds_ptr, self_va, OWNER_INNER);

    if (arg1 != 0) {
        func_02007f24(v_ptr, 1.55);
        DS_FIELD_W(s32, inner, INNER_F64, DS_FIELD_R(s32, v_ptr, 0));
        if (DS_FIELD_R(u8, inner, INNER_F40) == 0) {
            ds_stack_restore(mark);
            return;
        }

        c = func_0205e80c(0x3a0u, 3u, 4u);
        if (c != 0u) {
            c = func_020bbfe8(c);
        }
        func_020bbeb0(c, func_0205ab44(0xc38u));

        if (DS_FIELD_R(u8, inner, INNER_F6C3) != 0x17u) {
            id = DS_FIELD_R(u16, DS_ADDR(data_020f6bae),
                            (u32)DS_FIELD_R(u8, inner, INNER_F6C3) * ID_ENTRY_STRIDE);
            func_020bbf78(c, id, func_0205ab58((u16)id), 0);
        } else {
            DS_FIELD_W(u16, tab, 0,  DS_FIELD_R(u16, DS_ADDR(data_020ed2dc), 0));
            DS_FIELD_W(u16, tab, 2,  DS_FIELD_R(u16, DS_ADDR(data_020ed2dc), 2));
            DS_FIELD_W(u16, tab, 4,  DS_FIELD_R(u16, DS_ADDR(data_020ed2dc), 4));
            DS_FIELD_W(u16, tab, 6,  DS_FIELD_R(u16, DS_ADDR(data_020ed2dc), 6));
            DS_FIELD_W(u16, tab, 8,  DS_FIELD_R(u16, DS_ADDR(data_020ed2dc), 8));
            DS_FIELD_W(u16, tab, 10, DS_FIELD_R(u16, DS_ADDR(data_020ed2dc), 10));
            i  = (u32)func_02062a7c(0, 5);
            id = DS_FIELD_R(u16, tab, i * 2u);
            func_020bbf78(c, id, func_0205ab58((u16)id), 0);
        }

        DS_FIELD_W(s32, p_ptr, 0x0, DS_FIELD_R(s32, inner, INNER_TARGET_X));
        DS_FIELD_W(s32, p_ptr, 0x4,
                   DS_FIELD_R(s32, inner, INNER_TARGET_Y) + FX32_2_0);
        DS_FIELD_W(s32, p_ptr, 0x8, DS_FIELD_R(s32, inner, INNER_TARGET_Z));
        {
            Vec3 *dst = DS_PTR(Vec3, c + CHILD_POS_X);
            const Vec3 *src = DS_PTR(const Vec3, p_ptr);
            if (vec_ne(dst, src) != 0) {
                vec_set(dst, src);
                DS_FIELD_W(u8, c, CHILD_F45, 1u);
            }
        }
        func_020bc4cc(c, 1);
        DS_FIELD_W(u32, c, CHILD_F384,
                   DS_FIELD_R(u32, c, CHILD_F384) | 0x80000000u);
    } else {
        if (DS_FIELD_R(s32, inner, INNER_F64) >= 0) {
            ds_stack_restore(mark);
            return;
        }
        func_02007f24(a_ptr, 1.75);
        DS_FIELD_W(s32, inner, INNER_F64,
                   fxmulf(DS_FIELD_R(s32, inner, INNER_F64),
                          DS_FIELD_R(s32, a_ptr, 0)));
        func_02007f24(b_ptr, 2.0);
        lim = fxmul(DS_FIELD_R(s32, b_ptr, 0), FX32_MINUS_5_0);
        if (DS_FIELD_R(s32, inner, INNER_F64) < lim) {
            func_02007f24(d_ptr, 2.0);
            DS_FIELD_W(s32, inner, INNER_F64,
                       fxmul(DS_FIELD_R(s32, d_ptr, 0), FX32_MINUS_5_0));
        }
    }

    ds_stack_restore(mark);
}
