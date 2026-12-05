/* Converted from lsw2-cpp (func_020a5c68) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s16 x, y, z;} Pt16;

typedef struct {
    s32 v;} Fx;

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline Fx fx(s32 v) {
    Fx r = {v};
    return r;
}

static inline s32 fx_mul_fx(s32 a, Fx b) {
    return fx_mul(a, b.v);
}

/* hardware square-root unit registers */
enum {
    SQRTCNT     = 0x040002b0,
    SQRT_RESULT = 0x040002b4
};
enum {
    SQRTCNT_BUSY = 0x8000
};
enum {
    FX32_ONE = 0x1000
};

/* Sums the lengths of the path's segments (point i-1 to point i; hardware sqrt of the squared
 * fx32 delta) into *out. */
void func_020a5c68(ds_ptr out_va, ds_ptr self, ds_ptr path) {
    s32 *out = (out_va != 0u) ? DS_PTR(s32, out_va) : NULL;
    u8 i;
    ds_ptr prev_va;
    ds_ptr cur_va;
    Pt16 *prev;
    Pt16 *cur;
    s64 d;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 len;
    *out = 0;
    for (i = 1; i < func_02067b54(path); i++) {
        prev_va = (ds_ptr) func_02067b48(path, i - 1);
        cur_va  = (ds_ptr) func_02067b48(path, i);
        prev = DS_PTR(Pt16, prev_va);
        cur  = DS_PTR(Pt16, cur_va);
        dy   = prev->y << 12;
        dx   = prev->x << 12;
        dz   = prev->z << 12;
        dz   = (cur->z << 12) - dz;
        dx   = (cur->x << 12) - dx;
        dy   = (cur->y << 12) - dy;
        d    = (s64) dx * dx;
        d += (s64) dy * dy;
        d += (s64) dz * dz;
        DS_MMIO_W16(SQRTCNT, 1);
        DS_MMIO_W64(0x040002B8u, d << 2);
        while (DS_MMIO_R16(SQRTCNT) & SQRTCNT_BUSY) {
        }
        len = (DS_MMIO_R32(SQRT_RESULT) + 1) >> 1;
        if (len < 0) {
            len = fx_mul_fx(len, fx(-FX32_ONE));
        }
        *out += len;
    }
}
