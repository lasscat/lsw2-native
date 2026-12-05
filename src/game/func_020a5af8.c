/* Converted from lsw2-cpp (func_020a5af8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s16 x, y, z;
} Pt16;

typedef struct {
    s32 v;
} Fx;

enum {
    SQRTCNT_BUSY = 0x8000,
    FX32_ONE     = 0x1000
};

static inline Fx fx(s32 v) {
    Fx r;
    r.v = v;
    return r;
}

static inline s32 fx_mul_fx(s32 a, Fx b) {
    return (s32) (((s64) a * b.v + 0x800) >> 12);
}

/* Walks the path points pairwise (i-1, i), summing segment lengths (hardware sqrt of the
 * squared fx32 delta) until the sum reaches FxMul(*p1, *p2); then stores the segment's two
 * point indices and the remaining distance divided by the segment length. */
void func_020a5af8(ds_ptr self, ds_ptr out_start_va, ds_ptr out_end_va, ds_ptr out_frac_va, ds_ptr p1_va, ds_ptr p2_va) {
    u8 *out_start = (out_start_va != 0u) ? DS_PTR(u8, out_start_va) : NULL;
    u8 *out_end = (out_end_va != 0u) ? DS_PTR(u8, out_end_va) : NULL;
    s32 *out_frac = (out_frac_va != 0u) ? DS_PTR(s32, out_frac_va) : NULL;
    s32 *p1 = (p1_va != 0u) ? DS_PTR(s32, p1_va) : NULL;
    s32 *p2 = (p2_va != 0u) ? DS_PTR(s32, p2_va) : NULL;
    Pt16 *cur;
    u32 i;
    u32 j;
    Pt16 *prev;
    s32 total;
    s32 acc;
    s64 sum;
    u64 q;
    s32 dx, dy, dz;
    s32 len;

    total = (s32) (((s64) *p1 * *p2 + 0x800) >> 12);
    acc   = 0;
    for (i = 1u; i < (u32) func_02067b54(DS_FIELD_R(ds_ptr, self, 0x21cu)); i = (i + 1u) & 0xffu) {
        j    = i - 1u;
        prev = DS_PTR(Pt16, (ds_ptr) func_02067b48(DS_FIELD_R(ds_ptr, self, 0x21cu), (s32) j));
        cur  = DS_PTR(Pt16, (ds_ptr) func_02067b48(DS_FIELD_R(ds_ptr, self, 0x21cu), (s32) i));
        dy   = (s32) ((u32) (s32) cur->y << 12) - (s32) ((u32) (s32) prev->y << 12);
        dx   = (s32) ((u32) (s32) cur->x << 12) - (s32) ((u32) (s32) prev->x << 12);
        dz   = (s32) ((u32) (s32) cur->z << 12) - (s32) ((u32) (s32) prev->z << 12);
        sum  = (s64) dy * dy;
        sum += (s64) dx * dx;
        sum += (s64) dz * dz;
        q    = (u64) sum << 2;
        DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
        DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) q);
        DS_MMIO_W32(0x040002bcu, (u32) (q >> 32));
        while (DS_MMIO_R16(DS_REG_SQRTCNT) & SQRTCNT_BUSY) {
        }
        len = (s32) (DS_MMIO_R32(DS_REG_SQRT_RESULT) + 1u) >> 1;
        if (len < 0) {
            len = fx_mul_fx(len, fx(-FX32_ONE));
        }
        acc += len;
        if (acc >= total) {
            *out_start = (u8) j;
            *out_end   = (u8) i;
            *out_frac  = FX_Div(total - (acc - len), len);
            return;
        }
    }
}
