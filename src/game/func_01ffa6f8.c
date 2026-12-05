/* Converted from lsw2-cpp (func_01ffa6f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* s16 sine/cosine pairs: [i * 2] = sin, [i * 2 + 1] = cos, i = angle >> 4 */

enum {
    FX32_SHIFT        = 12,      /* 20.12 fixed-point fraction bits */
    FX32_HALF         = 0x800,    /* rounding term added before the shift */
    ANGLE_INDEX_SHIFT = 4 /* u16 angle >> 4 = sine table entry */
};

typedef struct {
    u16 v;} Ang;

static inline int ang_eq(u16 a, Ang b) {
    return a == b.v;
}

static inline int ang_is(u16 a, u16 v) {
    return ang_eq(a, (Ang) {v});
}

/* Byte offsets: table index i = a >> 4; sin at i*4, cos at i*4 + 2
 * (ARM: asr #4; lsl #1; lsl #1 for sin, +1 then lsl #1 for cos). */
static inline s32 fx_sin(u16 a) {
    return DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(a >> ANGLE_INDEX_SHIFT) * 4u);
}

static inline s32 fx_cos(u16 a) {
    return DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(a >> ANGLE_INDEX_SHIFT) * 4u + 2u);
}

static inline s32 fx_mul(s32 a, s32 b) {
    return ((s64) a * b + FX32_HALF) >> FX32_SHIFT;
}

/*
 * Build the 3x3 fixed-point rotation matrix m (9 s32 entries) from three
 * u16 angles rot[0..2] (callers pass an object's rotation and matrix).
 * When rot[0] and rot[2] are both zero only rot[1] remains, and the
 * matrix is built by func_020c8244 from the sine/cosine of rot[1].
 * func_01ffa958 multiplies vectors by the resulting matrix.
 */
void func_01ffa6f8(ds_ptr m_va, ds_ptr rot_va) {
    s32 *m = (m_va != 0u) ? DS_PTR(s32, m_va) : NULL;
    u16 *rot = (rot_va != 0u) ? DS_PTR(u16, rot_va) : NULL;
    s32 sx, cx, sy, cy, sz, cz;
    s32 sxsz, sxcz;
    s32 sin_v;
    s32 cos_v;

    if ((ang_is(rot[0], 0) && ang_is(rot[2], 0)) != 0) {
        /* ARM: ldrsh [r3,r4] (sin), ldrsh [r3,r2] (cos), then blx
         * func_020c8244. Load into sequential temporaries so the exact
         * ARM evaluation order is enforced without relying on C's
         * unspecified function-argument evaluation order. */
        sin_v = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(rot[1] >> ANGLE_INDEX_SHIFT) * 4u);
        cos_v = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(rot[1] >> ANGLE_INDEX_SHIFT) * 4u + 2u);
        func_020c8244(m_va, sin_v, cos_v);
        return;
    }
    sx   = fx_sin(rot[0]);
    cx   = fx_cos(rot[0]);
    sy   = fx_sin(rot[1]);
    cy   = fx_cos(rot[1]);
    sz   = fx_sin(rot[2]);
    cz   = fx_cos(rot[2]);
    sxsz = fx_mul(sx, sz);
    sxcz = fx_mul(sx, cz);
    m[0] = fx_mul(cy, cz) + fx_mul(sy, sxsz);
    m[1] = fx_mul(cx, sz);
    m[2] = fx_mul(cy, sxsz) - fx_mul(sy, cz);
    m[3] = fx_mul(sy, sxcz) - fx_mul(sz, cy);
    m[4] = fx_mul(cx, cz);
    m[5] = fx_mul(sy, sz) + fx_mul(sxcz, cy);
    m[6] = fx_mul(cx, sy);
    m[7] = -sx;
    m[8] = fx_mul(cx, cy);
}
