/*
 * lsw2-native: Pure C11 NitroSDK Fixed-Point Math, Vector & Matrix HLE Helpers.
 *
 * Verified against USA ARM9 objects (0x020c8144..0x020c96f4).
 * Hardware DIV / SQRT calls route through ds_mmio.h so bit-exact DS
 * coprocessor semantics (including divide-by-zero and rounding) are preserved.
 */
#include "ds_compat.h"
#include "game_protos.h"

void FX_DivAsync(s32 num, s32 den) {
    DS_MMIO_W16(DS_REG_DIVCNT, 1u);
    DS_MMIO_W32(DS_REG_DIV_NUMER + 0u, 0u);
    DS_MMIO_W32(DS_REG_DIV_NUMER + 4u, (u32)num);
    DS_MMIO_W32(DS_REG_DIV_DENOM + 0u, (u32)den);
    DS_MMIO_W32(DS_REG_DIV_DENOM + 4u, 0u);
}

s32 func_020c930c(void) {
    while ((DS_MMIO_R16(DS_REG_DIVCNT) & 0x8000u) != 0u) {
    }
    u32 lo      = DS_MMIO_R32(DS_REG_DIV_RESULT + 0u);
    u32 hi      = DS_MMIO_R32(DS_REG_DIV_RESULT + 4u);
    u64 raw     = ((u64)hi << 32) | (u64)lo;
    u64 rounded = raw + 0x80000ull;
    return (s32)(u32)(rounded >> 20);
}

s32 FX_Div(s32 num, s32 den) {
    FX_DivAsync(num, den);
    return func_020c930c();
}

s32 FX_Sqrt(s32 x) {
    if (x <= 0) {
        return 0;
    }
    DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
    DS_MMIO_W32(DS_REG_SQRT_PARAM + 0u, 0u);
    DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32)x);
    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) != 0u) {
    }
    u32 res = DS_MMIO_R32(DS_REG_SQRT_RESULT);
    return (s32)((res + 0x200u) >> 10);
}

s32 func_020c93c8(s32 num, s32 den) {
    DS_MMIO_W16(DS_REG_DIVCNT, 0u);
    DS_MMIO_W32(DS_REG_DIV_NUMER + 0u, (u32)num);
    DS_MMIO_W32(DS_REG_DIV_DENOM + 0u, (u32)den);
    DS_MMIO_W32(DS_REG_DIV_DENOM + 4u, 0u);
    while ((DS_MMIO_R16(DS_REG_DIVCNT) & 0x8000u) != 0u) {
    }
    return (s32)DS_MMIO_R32(DS_REG_DIVREM_RESULT);
}

static u16 fx_atan_table_lookup(u32 idx) {
    ds_ptr table_va = DS_ADDR(FX_AtanIdxTable_);
    if (*DS_PTR(const u16, table_va + 127u * 2u) != 0u) {
        return *DS_PTR(const u16, table_va + idx * 2u);
    }

    /* ROM-less fallback without <math.h>: range-reduced atan on [0, 1] -> [0, 0x2000]. */
    static const f64 k_pi_4   = 0.78539816339744830962;
    static const f64 k_atan_s = 10430.378350470452725; /* 32768.0 / pi */
    f64              t        = (f64)idx / 128.0;
    f64              rad;

    if (t > 0.41421356237309504880) {
        f64 u  = (t - 1.0) / (t + 1.0);
        f64 u2 = u * u;
        f64 p  = u * (1.0 - u2 * ((1.0 / 3.0) - u2 * ((1.0 / 5.0) - u2 * ((1.0 / 7.0) -
                 u2 * ((1.0 / 9.0) - u2 * ((1.0 / 11.0) - u2 * (1.0 / 13.0)))))));
        rad    = k_pi_4 + p;
    } else {
        f64 t2 = t * t;
        rad    = t * (1.0 - t2 * ((1.0 / 3.0) - t2 * ((1.0 / 5.0) - t2 * ((1.0 / 7.0) -
                 t2 * ((1.0 / 9.0) - t2 * ((1.0 / 11.0) - t2 * (1.0 / 13.0)))))));
    }
    return (u16)(rad * k_atan_s + 0.5);
}

u16 FX_AtanIdx(s32 x) {
    if (x >= 0) {
        if (x > 0x1000) {
            s32 inv = FX_Div(0x1000, x);
            return (u16)(0x4000u - fx_atan_table_lookup((u32)(inv >> 5) & 0x7Fu));
        }
        if (x == 0x1000) {
            return 0x2000u;
        }
        return fx_atan_table_lookup((u32)(x >> 5) & 0x7Fu);
    } else {
        s32 ax = (s32)(0u - (u32)x);
        if (ax > 0x1000) {
            s32 inv = FX_Div(0x1000, ax);
            return (u16)(fx_atan_table_lookup((u32)(inv >> 5) & 0x7Fu) - 0x4000u);
        }
        if (ax == 0x1000) {
            return 0xE000u;
        }
        return (u16)(0u - fx_atan_table_lookup((u32)(ax >> 5) & 0x7Fu));
    }
}

void VEC_CrossProduct(ds_ptr a_va, ds_ptr b_va, ds_ptr axb_va) {
    s32 ax = *DS_PTR(const s32, a_va + 0u);
    s32 ay = *DS_PTR(const s32, a_va + 4u);
    s32 az = *DS_PTR(const s32, a_va + 8u);
    s32 bx = *DS_PTR(const s32, b_va + 0u);
    s32 by = *DS_PTR(const s32, b_va + 4u);
    s32 bz = *DS_PTR(const s32, b_va + 8u);

    s32 x = (s32)(((s64)ay * bz - (s64)az * by + (1 << 11)) >> 12);
    s32 y = (s32)(((s64)az * bx - (s64)ax * bz + (1 << 11)) >> 12);
    s32 z = (s32)(((s64)ax * by - (s64)ay * bx + (1 << 11)) >> 12);

    *DS_PTR(s32, axb_va + 0u) = x;
    *DS_PTR(s32, axb_va + 4u) = y;
    *DS_PTR(s32, axb_va + 8u) = z;
}

void VEC_Normalize(ds_ptr src_va, ds_ptr dst_va) {
    s32 sx = *DS_PTR(const s32, src_va + 0u);
    s32 sy = *DS_PTR(const s32, src_va + 4u);
    s32 sz = *DS_PTR(const s32, src_va + 8u);

    s64 t = (s64)sx * sx + (s64)sy * sy + (s64)sz * sz;

    DS_MMIO_W16(DS_REG_DIVCNT, 2u);
    DS_MMIO_W64(DS_REG_DIV_NUMER, 1ull << 56);
    DS_MMIO_W64(DS_REG_DIV_DENOM, (u64)t);

    DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
    DS_MMIO_W64(DS_REG_SQRT_PARAM, (u64)t << 2);

    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) != 0u) {
    }
    s32 sq = (s32)DS_MMIO_R32(DS_REG_SQRT_RESULT);

    while ((DS_MMIO_R16(DS_REG_DIVCNT) & 0x8000u) != 0u) {
    }
    s64 div = (s64)DS_MMIO_R64(DS_REG_DIV_RESULT);
    div *= (s64)sq;

    *DS_PTR(s32, dst_va + 0u) = (s32)((div * sx + (1ll << 44)) >> 45);
    *DS_PTR(s32, dst_va + 4u) = (s32)((div * sy + (1ll << 44)) >> 45);
    *DS_PTR(s32, dst_va + 8u) = (s32)((div * sz + (1ll << 44)) >> 45);
}

s32 VEC_Mag(ds_ptr v_va) {
    s32 vx = *DS_PTR(const s32, v_va + 0u);
    s32 vy = *DS_PTR(const s32, v_va + 4u);
    s32 vz = *DS_PTR(const s32, v_va + 8u);
    s64 t  = ((s64)vx * vx + (s64)vy * vy + (s64)vz * vz) << 2;

    DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
    DS_MMIO_W64(DS_REG_SQRT_PARAM, (u64)t);
    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) != 0u) {
    }
    return ((s32)DS_MMIO_R32(DS_REG_SQRT_RESULT) + 1) >> 1;
}

s32 MTX_Identity44_(ds_ptr m_va) {
    for (u32 i = 0u; i < 16u; i++) {
        s32 v = ((i % 5u) == 0u) ? 0x1000 : 0;
        *DS_PTR(s32, m_va + i * 4u) = v;
    }
    return (s32)(m_va + 0x40u);
}

s32 MTX_Identity33_(ds_ptr m_va) {
    for (u32 i = 0u; i < 9u; i++) {
        s32 v = ((i % 4u) == 0u) ? 0x1000 : 0;
        *DS_PTR(s32, m_va + i * 4u) = v;
    }
    return (s32)(m_va + 0x20u);
}

void MTX_Copy44To43_(ds_ptr src_va, ds_ptr dst_va) {
    s32 tmp[12];
    for (u32 r = 0u; r < 4u; r++) {
        for (u32 c = 0u; c < 3u; c++) {
            tmp[r * 3u + c] = *DS_PTR(const s32, src_va + (r * 4u + c) * 4u);
        }
    }
    for (u32 i = 0u; i < 12u; i++) {
        *DS_PTR(s32, dst_va + i * 4u) = tmp[i];
    }
}

s32 MTX_Copy43To44_(ds_ptr src_va, ds_ptr dst_va) {
    s32 tmp[12];
    for (u32 i = 0u; i < 12u; i++) {
        tmp[i] = *DS_PTR(const s32, src_va + i * 4u);
    }
    for (u32 r = 0u; r < 4u; r++) {
        *DS_PTR(s32, dst_va + (r * 4u + 0u) * 4u) = tmp[r * 3u + 0u];
        *DS_PTR(s32, dst_va + (r * 4u + 1u) * 4u) = tmp[r * 3u + 1u];
        *DS_PTR(s32, dst_va + (r * 4u + 2u) * 4u) = tmp[r * 3u + 2u];
        *DS_PTR(s32, dst_va + (r * 4u + 3u) * 4u) = (r == 3u) ? 0x1000 : 0;
    }
    return 0;
}

void MTX_ScaleApply33(ds_ptr src_va, ds_ptr dst_va, s32 x, s32 y, s32 z) {
    s32 scales[3] = { x, y, z };
    for (u32 r = 0u; r < 3u; r++) {
        s32 s = scales[r];
        for (u32 c = 0u; c < 3u; c++) {
            s32 v = *DS_PTR(const s32, src_va + (r * 3u + c) * 4u);
            *DS_PTR(s32, dst_va + (r * 3u + c) * 4u) = (s32)(((s64)s * v) >> 12);
        }
    }
}

void MTX_ScaleApply43(ds_ptr src_va, ds_ptr dst_va, s32 x, s32 y, s32 z) {
    MTX_ScaleApply33(src_va, dst_va, x, y, z);
    for (u32 c = 0u; c < 3u; c++) {
        *DS_PTR(s32, dst_va + (9u + c) * 4u) = *DS_PTR(const s32, src_va + (9u + c) * 4u);
    }
}

void MTX_Concat44(ds_ptr a_va, ds_ptr b_va, ds_ptr ab_va) {
    s32 a[16];
    s32 b[16];
    s32 tmp[16];

    for (u32 i = 0u; i < 16u; i++) {
        a[i] = *DS_PTR(const s32, a_va + i * 4u);
        b[i] = *DS_PTR(const s32, b_va + i * 4u);
    }

    for (u32 r = 0u; r < 4u; r++) {
        s32 a0 = a[r * 4u + 0u];
        s32 a1 = a[r * 4u + 1u];
        s32 a2 = a[r * 4u + 2u];
        s32 a3 = a[r * 4u + 3u];
        for (u32 c = 0u; c < 4u; c++) {
            s64 sum = (s64)a0 * b[0u * 4u + c] + (s64)a1 * b[1u * 4u + c] +
                      (s64)a2 * b[2u * 4u + c] + (s64)a3 * b[3u * 4u + c];
            tmp[r * 4u + c] = (s32)(sum >> 12);
        }
    }

    for (u32 i = 0u; i < 16u; i++) {
        *DS_PTR(s32, ab_va + i * 4u) = tmp[i];
    }
}

void MTX_Concat43(ds_ptr a_va, ds_ptr b_va, ds_ptr ab_va) {
    s32 a[12];
    s32 b[12];
    s32 tmp[12];

    for (u32 i = 0u; i < 12u; i++) {
        a[i] = *DS_PTR(const s32, a_va + i * 4u);
        b[i] = *DS_PTR(const s32, b_va + i * 4u);
    }

    for (u32 r = 0u; r < 3u; r++) {
        s32 a0 = a[r * 3u + 0u];
        s32 a1 = a[r * 3u + 1u];
        s32 a2 = a[r * 3u + 2u];
        for (u32 c = 0u; c < 3u; c++) {
            s64 sum = (s64)a0 * b[0u * 3u + c] + (s64)a1 * b[1u * 3u + c] + (s64)a2 * b[2u * 3u + c];
            tmp[r * 3u + c] = (s32)(sum >> 12);
        }
    }
    for (u32 c = 0u; c < 3u; c++) {
        s64 sum = (s64)a[9u] * b[0u * 3u + c] + (s64)a[10u] * b[1u * 3u + c] + (s64)a[11u] * b[2u * 3u + c];
        tmp[9u + c] = (s32)(sum >> 12) + b[9u + c];
    }

    for (u32 i = 0u; i < 12u; i++) {
        *DS_PTR(s32, ab_va + i * 4u) = tmp[i];
    }
}

s32 func_020c8228(ds_ptr m_va, s16 sin_val, s16 cos_val) {
    *DS_PTR(s32, m_va + 0x00u) = 0x1000;
    *DS_PTR(s32, m_va + 0x04u) = 0;
    *DS_PTR(s32, m_va + 0x08u) = 0;
    *DS_PTR(s32, m_va + 0x0Cu) = 0;
    *DS_PTR(s32, m_va + 0x10u) = (s32)cos_val;
    *DS_PTR(s32, m_va + 0x14u) = (s32)sin_val;
    *DS_PTR(s32, m_va + 0x18u) = 0;
    *DS_PTR(s32, m_va + 0x1Cu) = -(s32)sin_val;
    *DS_PTR(s32, m_va + 0x20u) = (s32)cos_val;
    return (s32)m_va;
}

void func_020c8244(ds_ptr m_va, s16 sin_val, s16 cos_val) {
    *DS_PTR(s32, m_va + 0x00u) = (s32)cos_val;
    *DS_PTR(s32, m_va + 0x04u) = 0;
    *DS_PTR(s32, m_va + 0x08u) = -(s32)sin_val;
    *DS_PTR(s32, m_va + 0x0Cu) = 0;
    *DS_PTR(s32, m_va + 0x10u) = 0x1000;
    *DS_PTR(s32, m_va + 0x14u) = 0;
    *DS_PTR(s32, m_va + 0x18u) = (s32)sin_val;
    *DS_PTR(s32, m_va + 0x1Cu) = 0;
    *DS_PTR(s32, m_va + 0x20u) = (s32)cos_val;
}

void func_020c8260(ds_ptr a_va, ds_ptr b_va, ds_ptr ab_va) {
    s32 a[9];
    s32 b[9];
    s32 tmp[9];

    for (u32 i = 0u; i < 9u; i++) {
        a[i] = *DS_PTR(const s32, a_va + i * 4u);
        b[i] = *DS_PTR(const s32, b_va + i * 4u);
    }

    for (u32 r = 0u; r < 3u; r++) {
        s32 a0 = a[r * 3u + 0u];
        s32 a1 = a[r * 3u + 1u];
        s32 a2 = a[r * 3u + 2u];
        for (u32 c = 0u; c < 3u; c++) {
            s64 sum = (s64)a0 * b[0u * 3u + c] + (s64)a1 * b[1u * 3u + c] + (s64)a2 * b[2u * 3u + c];
            tmp[r * 3u + c] = (s32)(sum >> 12);
        }
    }

    for (u32 i = 0u; i < 9u; i++) {
        *DS_PTR(s32, ab_va + i * 4u) = tmp[i];
    }
}

s32 func_020c8bd0(ds_ptr src_va, ds_ptr dst_va) {
    s32 tmp[16];
    for (u32 r = 0u; r < 4u; r++) {
        for (u32 c = 0u; c < 4u; c++) {
            tmp[c * 4u + r] = *DS_PTR(const s32, src_va + (r * 4u + c) * 4u);
        }
    }
    for (u32 i = 0u; i < 16u; i++) {
        *DS_PTR(s32, dst_va + i * 4u) = tmp[i];
    }
    return (s32)(src_va + 0x28u);
}
