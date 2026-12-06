/* Converted from lsw2-cpp (func_02038c64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;
} Vec3;

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline void vec_copy(ds_ptr dst_va, ds_ptr src_va) {
    if (dst_va != src_va) {
        DS_FIELD_W(s32, dst_va, 0u, DS_FIELD_R(s32, src_va, 0u));
        DS_FIELD_W(s32, dst_va, 4u, DS_FIELD_R(s32, src_va, 4u));
        DS_FIELD_W(s32, dst_va, 8u, DS_FIELD_R(s32, src_va, 8u));
    }
}

static inline void vec_normalize(ds_ptr v_va) {
    s32 x = DS_FIELD_R(s32, v_va, 0u);
    s32 y = DS_FIELD_R(s32, v_va, 4u);
    s32 z = DS_FIELD_R(s32, v_va, 8u);
    s64 t = (s64) y * y + (s64) x * x + (s64) z * z;
    s32 sq;
    u32 lo;
    s32 hi;
    s64 div;

    DS_MMIO_W16(DS_REG_DIVCNT, 2u);
    DS_MMIO_W32(DS_REG_DIV_NUMER, 0u);
    DS_MMIO_W32(DS_REG_DIV_NUMER + 4u, 0x01000000u);
    DS_MMIO_W32(DS_REG_DIV_DENOM, (u32) (u64) t);
    DS_MMIO_W32(DS_REG_DIV_DENOM + 4u, (u32) ((u64) t >> 32));
    DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
    DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) ((u64) t << 2));
    DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32) (((u64) t << 2) >> 32));
    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) != 0u) {
    }
    sq = (s32) DS_MMIO_R32(DS_REG_SQRT_RESULT);
    while ((DS_MMIO_R16(DS_REG_DIVCNT) & 0x8000u) != 0u) {
    }
    lo  = DS_MMIO_R32(DS_REG_DIV_RESULT);
    hi  = (s32) DS_MMIO_R32(DS_REG_DIV_RESULT + 4u);
    div = (s64) (((u64) (u32) hi << 32) | (u64) lo);
    div *= sq;
    DS_FIELD_W(s32, v_va, 0u, (s32) ((div * x + ((s64) 1 << 44)) >> 45));
    DS_FIELD_W(s32, v_va, 4u, (s32) ((div * y + ((s64) 1 << 44)) >> 45));
    DS_FIELD_W(s32, v_va, 8u, (s32) ((div * z + ((s64) 1 << 44)) >> 45));
}

static inline f64 u64_to_f64(u64 bits) {
    union {
        u64 u;
        f64 d;
    } cvt;
    cvt.u = bits;
    return cvt.d;
}

void func_02038c64(ds_ptr arg0) {
    ds_ptr r5     = arg0;
    u8 st         = DS_FIELD_R(u8, r5, 0xdu);
    ds_ptr mark   = ds_stack_mark();
    ds_ptr sp_va  = ds_stack_alloc(0x130u);

    switch (st) {
        case 0: {
            ds_ptr gate = DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad0u);
            ds_ptr r4;
            ds_ptr v;
            ds_ptr sp_f4  = sp_va + 0xf4u;
            ds_ptr sp_e8  = sp_va + 0xe8u;
            ds_ptr sp_dc  = sp_va + 0xdcu;
            ds_ptr sp_124 = sp_va + 0x124u;

            {
                ds_ptr gate_target = DS_FIELD_R(ds_ptr, gate, 0x10u);
                if (gate_target != 0u) {
                    func_0209d068((s32) gate_target, DS_FIELD_R(ds_ptr, r5, 4u));
                }
            }
            if (DS_FIELD_R(ds_ptr, r5, 0x18u) != 0u) {
                func_0201812c(DS_FIELD_R(ds_ptr, r5, 4u),
                              DS_FIELD_R(ds_ptr, r5, 0x18u) + 0xb0u, 0);
            } else {
                func_0201812c(DS_FIELD_R(ds_ptr, r5, 4u),
                              DS_FIELD_R(ds_ptr, r5, 0x14u) + 0xb0u, 0);
            }
            r4 = DS_FIELD_R(ds_ptr, r5, 4u);
            DS_FIELD_W(u16, r4, 0x6b4u, DS_FIELD_R(u16, r4, 0xcau));
            if (DS_FIELD_R(u8, r4, 0xd0u) != 0u) {
                DS_FIELD_W(u8, r4, 0xd1u, 1u);
                DS_FIELD_W(u8, r4, 0xd0u, 0u);
                func_01ffa6f8(r4 + 0x8cu, r4 + 0xc8u);
            }
            DS_FIELD_W(s32, sp_e8, 0u, 0);
            DS_FIELD_W(s32, sp_e8, 4u, 0x6000);
            DS_FIELD_W(s32, sp_e8, 8u, 0x1000);
            func_01ffa958(sp_f4, r4 + 0x8cu, sp_e8);
            vec_copy(r5 + 0x30u, sp_f4);
            r4 = DS_FIELD_R(ds_ptr, r5, 4u);
            DS_FIELD_W(s32, sp_124, 0u, DS_FIELD_R(s32, r4, 0xb0u) + DS_FIELD_R(s32, r5, 0x30u));
            DS_FIELD_W(s32, sp_124, 4u, DS_FIELD_R(s32, r4, 0xb4u) + DS_FIELD_R(s32, r5, 0x34u));
            DS_FIELD_W(s32, sp_124, 8u, DS_FIELD_R(s32, r4, 0xb8u) + DS_FIELD_R(s32, r5, 0x38u));
            v = func_0205e80c(0x1d4u, 1u, 4);
            if (v != 0u) {
                v = func_02001a78(v,
                                  0x2d,
                                  (DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, r5, 4u), 8u) & 0x80000000u) ? 0 : 1);
            }
            DS_FIELD_W(ds_ptr, r5, 0x1cu, v);
            vec_copy(v + 0x1bcu, sp_124);
            vec_copy(v + 0x1c8u, sp_124);
            func_02001b28(v);
            DS_FIELD_W(s32, r5, 0x2cu, 15);
            {
                ds_ptr r1p = DS_FIELD_R(ds_ptr, r5, 0x14u);
                s32 dx     = DS_FIELD_R(s32, r1p, 0xb0u) - DS_FIELD_R(s32, sp_124, 0u);
                s32 dy     = DS_FIELD_R(s32, r1p, 0xb4u) - DS_FIELD_R(s32, sp_124, 4u);
                s32 dz     = DS_FIELD_R(s32, r1p, 0xb8u) - DS_FIELD_R(s32, sp_124, 8u);
                DS_FIELD_W(s32, sp_dc, 8u, FX_Div(dz, 0xf000));
                DS_FIELD_W(s32, sp_dc, 4u, FX_Div(dy, 0xf000));
                DS_FIELD_W(s32, sp_dc, 0u, FX_Div(dx, 0xf000));
            }
            vec_copy(r5 + 0x20u, sp_dc);
            {
                ds_ptr obj = DS_FIELD_R(ds_ptr, r5, 4u);
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x5d, 1, 1, 0);
                func_020b95bc(0x3fu, DS_FIELD_R(ds_ptr, r5, 4u));
                obj = DS_FIELD_R(ds_ptr, r5, 4u);
                vec_copy(obj + 0x60u, DS_ADDR(data_020ff9b4));
                DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, r5, 4u), 0x6bau, 1u);
            }
            DS_FIELD_W(u8, r5, 0xdu, 7u);
            break;
        }
        case 7: {
            s32 cnt = DS_FIELD_R(s32, r5, 0x2cu) - 1;
            DS_FIELD_W(s32, r5, 0x2cu, cnt);
            if (cnt == 0) {
                ds_ptr dst = DS_FIELD_R(ds_ptr, r5, 0x1cu);
                ds_ptr a   = DS_FIELD_R(ds_ptr, r5, 0x14u);
                ds_ptr src = DS_FIELD_R(ds_ptr, r5, 0x18u);
                if (src != 0u) {
                    ds_ptr obj;
                    vec_copy(dst + 0x1c8u, a + 0xb0u);
                    func_02001b28(dst);
                    func_020b95bc(0x3du, DS_FIELD_R(ds_ptr, r5, 4u));
                    obj = DS_FIELD_R(ds_ptr, r5, 4u);
                    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 2, 0, 1, 0);
                    func_02007f24(sp_va + 0x74u, u64_to_f64(0x3ff8cccccccccccduLL));
                    DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, r5, 4u), 0x64u, DS_FIELD_R(s32, sp_va, 0x74u));
                    DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, r5, 4u), 0x40u, 0u);
                    DS_FIELD_W(u8, r5, 0xdu, 9u);
                } else {
                    ds_ptr obj;
                    vec_copy(dst + 0x1c8u, a + 0xb0u);
                    func_02001b28(dst);
                    obj = DS_FIELD_R(ds_ptr, r5, 4u);
                    vec_copy(obj + 0x60u, r5 + 0x20u);
                    DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, r5, 4u), 0x40u, 0u);
                    obj = DS_FIELD_R(ds_ptr, r5, 4u);
                    DS_FIELD_W(u32, obj, 8u, DS_FIELD_R(u32, obj, 8u) & ~0x200u);
                    obj = DS_FIELD_R(ds_ptr, r5, 4u);
                    DS_FIELD_W(u32, obj, 8u, DS_FIELD_R(u32, obj, 8u) & ~0x20u);
                    func_020b95bc(0x3eu, DS_FIELD_R(ds_ptr, r5, 4u));
                    DS_FIELD_W(s32, r5, 0x2cu, 15);
                    obj = DS_FIELD_R(ds_ptr, r5, 4u);
                    vec_copy(obj + 0x60u, r5 + 0x20u);
                    DS_FIELD_W(u8, r5, 0xdu, 8u);
                }
            } else {
                ds_ptr v      = DS_FIELD_R(ds_ptr, r5, 0x1cu);
                ds_ptr sp_d0  = sp_va + 0xd0u;
                s32 x         = DS_FIELD_R(s32, v, 0x1c8u) + DS_FIELD_R(s32, r5, 0x20u);
                s32 y         = DS_FIELD_R(s32, v, 0x1ccu) + DS_FIELD_R(s32, r5, 0x24u);
                s32 z         = DS_FIELD_R(s32, v, 0x1d0u) + DS_FIELD_R(s32, r5, 0x28u);
                DS_FIELD_W(s32, sp_d0, 0u, x);
                DS_FIELD_W(s32, sp_d0, 4u, y);
                DS_FIELD_W(s32, sp_d0, 8u, z);
                vec_copy(v + 0x1c8u, sp_d0);
                func_02001b28(v);
            }
            break;
        }
        case 8: {
            s32 cnt = DS_FIELD_R(s32, r5, 0x2cu) - 1;
            DS_FIELD_W(s32, r5, 0x2cu, cnt);
            if (cnt == 0) {
                ds_ptr obj = DS_FIELD_R(ds_ptr, r5, 4u);
                vec_copy(obj + 0x60u, r5 + 0x20u);
                func_020111c4(sp_va + 0x70u, DS_FIELD_R(ds_ptr, r5, 4u) + 0x60u);
                if (DS_FIELD_R(s32, sp_va, 0x70u) > 0x4000) {
                    obj = DS_FIELD_R(ds_ptr, r5, 4u);
                    if (DS_FIELD_R(s32, obj, 0x60u) == 0 &&
                        DS_FIELD_R(s32, obj, 0x64u) == 0 &&
                        DS_FIELD_R(s32, obj, 0x68u) == 0) {
                        vec_copy(obj + 0x60u, DS_ADDR(data_020ff9b4));
                    } else {
                        vec_normalize(obj + 0x60u);
                    }
                    obj = DS_FIELD_R(ds_ptr, r5, 4u);
                    DS_FIELD_W(s32, obj, 0x60u, fx_mul(DS_FIELD_R(s32, obj, 0x60u), 0x2000));
                    DS_FIELD_W(s32, obj, 0x64u, fx_mul(DS_FIELD_R(s32, obj, 0x64u), 0x2000));
                    DS_FIELD_W(s32, obj, 0x68u, fx_mul(DS_FIELD_R(s32, obj, 0x68u), 0x2000));
                }
                {
                    ds_ptr a = DS_FIELD_R(ds_ptr, r5, 0x14u);
                    obj      = DS_FIELD_R(ds_ptr, r5, 4u);
                    if (DS_FIELD_R(s32, obj, 0xb0u) != DS_FIELD_R(s32, a, 0xb0u) ||
                        DS_FIELD_R(s32, obj, 0xb4u) != DS_FIELD_R(s32, a, 0xb4u) ||
                        DS_FIELD_R(s32, obj, 0xb8u) != DS_FIELD_R(s32, a, 0xb8u)) {
                        vec_copy(obj + 0xb0u, a + 0xb0u);
                        DS_FIELD_W(u8, obj, 0xd1u, 1u);
                    }
                    func_02039e5c(r5);
                }
            } else {
                ds_ptr v     = DS_FIELD_R(ds_ptr, r5, 0x1cu);
                ds_ptr sp_c4 = sp_va + 0xc4u;
                s32 x        = DS_FIELD_R(s32, v, 0x1bcu) + DS_FIELD_R(s32, r5, 0x20u);
                s32 y        = DS_FIELD_R(s32, v, 0x1c0u) + DS_FIELD_R(s32, r5, 0x24u);
                s32 z        = DS_FIELD_R(s32, v, 0x1c4u) + DS_FIELD_R(s32, r5, 0x28u);
                vec_copy(DS_FIELD_R(ds_ptr, r5, 4u) + 0x60u, r5 + 0x20u);
                DS_FIELD_W(s32, sp_c4, 0u, x);
                DS_FIELD_W(s32, sp_c4, 4u, y);
                DS_FIELD_W(s32, sp_c4, 8u, z);
                vec_copy(v + 0x1bcu, sp_c4);
                func_02001b28(v);
            }
            break;
        }
        case 9: {
            ds_ptr obj = DS_FIELD_R(ds_ptr, r5, 4u);
            if (DS_FIELD_R(s32, obj, 0x64u) > 0) {
                ds_ptr v     = DS_FIELD_R(ds_ptr, r5, 0x1cu);
                ds_ptr sp_a0 = sp_va + 0xa0u;
                DS_FIELD_W(s32, sp_a0, 0u, DS_FIELD_R(s32, obj, 0xb0u) + DS_FIELD_R(s32, r5, 0x30u));
                DS_FIELD_W(s32, sp_a0, 4u, DS_FIELD_R(s32, obj, 0xb4u) + DS_FIELD_R(s32, r5, 0x34u));
                DS_FIELD_W(s32, sp_a0, 8u, DS_FIELD_R(s32, obj, 0xb8u) + DS_FIELD_R(s32, r5, 0x38u));
                vec_copy(v + 0x1bcu, sp_a0);
                func_02001b28(v);
            } else {
                ds_ptr a;
                ds_ptr src;
                ds_ptr sp_118 = sp_va + 0x118u;
                ds_ptr sp_10c = sp_va + 0x10cu;
                ds_ptr sp_b8  = sp_va + 0xb8u;
                ds_ptr sp_ac  = sp_va + 0xacu;
                s32 dx, dy, dz;
                s64 t;
                s32 l1, l2, dot, c, q;
                u16 adx;

                vec_copy(obj + 0x60u, DS_ADDR(data_020ff9b4));
                DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, r5, 4u), 0x40u, 0u);
                obj = DS_FIELD_R(ds_ptr, r5, 4u);
                DS_FIELD_W(u32, obj, 8u, DS_FIELD_R(u32, obj, 8u) & ~0x200u);
                obj = DS_FIELD_R(ds_ptr, r5, 4u);
                DS_FIELD_W(u32, obj, 8u, DS_FIELD_R(u32, obj, 8u) & ~0x20u);
                DS_VCALL(DS_FIELD_R(ds_ptr, r5, 4u), 0x24u,
                         void (*)(ds_ptr, s32, s32, s32, s32),
                         DS_FIELD_R(ds_ptr, r5, 4u), 0x5d, 1, 1, 0);
                DS_FIELD_W(s32, r5, 0x2cu, 0x32);
                src = DS_FIELD_R(ds_ptr, r5, 0x18u);
                vec_copy(r5 + 0x3cu, src + 0xb0u);
                DS_FIELD_W(s32, r5, 0x40u, DS_FIELD_R(s32, r5, 0x40u) + 0xa000);

                a   = DS_FIELD_R(ds_ptr, r5, 0x14u);
                obj = DS_FIELD_R(ds_ptr, r5, 4u);
                dx  = DS_FIELD_R(s32, a, 0xb0u) - DS_FIELD_R(s32, obj, 0xb0u);
                dy  = DS_FIELD_R(s32, a, 0xb4u) - DS_FIELD_R(s32, obj, 0xb4u);
                dz  = DS_FIELD_R(s32, a, 0xb8u) - DS_FIELD_R(s32, obj, 0xb8u);
                DS_FIELD_W(s32, sp_118, 0u, dx);
                DS_FIELD_W(s32, sp_118, 4u, dy);
                DS_FIELD_W(s32, sp_118, 8u, dz);

                t = (s64) dy * dy + (s64) dx * dx + (s64) dz * dz;
                DS_FIELD_W(s32, sp_10c, 0u, DS_FIELD_R(s32, a, 0xb0u) - DS_FIELD_R(s32, r5, 0x3cu));
                DS_FIELD_W(s32, sp_10c, 4u, DS_FIELD_R(s32, a, 0xb4u) - DS_FIELD_R(s32, r5, 0x40u));
                DS_FIELD_W(s32, sp_10c, 8u, DS_FIELD_R(s32, a, 0xb8u) - DS_FIELD_R(s32, r5, 0x44u));

                DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
                DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) ((u64) t << 2));
                DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32) (((u64) t << 2) >> 32));
                while ((DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) != 0u) {
                }
                l1 = ((s32) DS_MMIO_R32(DS_REG_SQRT_RESULT) + 1) >> 1;
                DS_FIELD_W(s32, r5, 0x64u, l1);

                {
                    s32 x2 = DS_FIELD_R(s32, sp_10c, 0u);
                    s32 y2 = DS_FIELD_R(s32, sp_10c, 4u);
                    s32 z2 = DS_FIELD_R(s32, sp_10c, 8u);
                    s64 t2 = (s64) y2 * y2 + (s64) x2 * x2 + (s64) z2 * z2;
                    DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
                    DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) ((u64) t2 << 2));
                    DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32) (((u64) t2 << 2) >> 32));
                    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) != 0u) {
                    }
                    l2 = ((s32) DS_MMIO_R32(DS_REG_SQRT_RESULT) + 1) >> 1;
                    DS_FIELD_W(s32, r5, 0x68u, l2);
                }

                DS_FIELD_W(s32, sp_b8, 8u, FX_Div(DS_FIELD_R(s32, sp_118, 8u), -l1));
                DS_FIELD_W(s32, sp_b8, 4u, FX_Div(DS_FIELD_R(s32, sp_118, 4u), -l1));
                DS_FIELD_W(s32, sp_b8, 0u, FX_Div(DS_FIELD_R(s32, sp_118, 0u), -l1));
                vec_copy(r5 + 0x48u, sp_b8);

                func_02039eec(sp_ac, sp_118, sp_10c);
                vec_copy(r5 + 0x54u, sp_ac);
                if (DS_FIELD_R(s32, r5, 0x54u) == 0 &&
                    DS_FIELD_R(s32, r5, 0x58u) == 0 &&
                    DS_FIELD_R(s32, r5, 0x5cu) == 0) {
                    vec_copy(r5 + 0x54u, DS_ADDR(data_020ff9b4));
                } else {
                    vec_normalize(r5 + 0x54u);
                }

                {
                    s64 d64 = (s64) DS_FIELD_R(s32, sp_118, 4u) * DS_FIELD_R(s32, sp_10c, 4u) +
                              (s64) DS_FIELD_R(s32, sp_118, 0u) * DS_FIELD_R(s32, sp_10c, 0u) +
                              (s64) DS_FIELD_R(s32, sp_118, 8u) * DS_FIELD_R(s32, sp_10c, 8u);
                    dot = (s32) ((d64 + 0x800) >> 12);
                }
                c = FX_Div(dot, fx_mul(DS_FIELD_R(s32, r5, 0x64u), DS_FIELD_R(s32, r5, 0x68u)));
                q = FX_Sqrt(0x1000 - fx_mul(c, c));
                adx = FX_AtanIdx(FX_Div(q, c));
                DS_FIELD_W(u16, r5, 0x60u, adx);
                if ((s16) adx < 0) {
                    DS_FIELD_W(u16, r5, 0x60u, (u16) (adx + 0x8000u));
                }
                DS_FIELD_W(u8, r5, 0xdu, 10u);
            }
            break;
        }
        case 10: {
            s32 cnt = DS_FIELD_R(s32, r5, 0x2cu) - 1;
            DS_FIELD_W(s32, r5, 0x2cu, cnt);
            if (cnt == 0) {
                ds_ptr obj = DS_FIELD_R(ds_ptr, r5, 4u);
                vec_copy(obj + 0x60u, DS_ADDR(data_020ff9b4));
                obj = DS_FIELD_R(ds_ptr, r5, 4u);
                if (DS_FIELD_R(s32, obj, 0xb0u) != DS_FIELD_R(s32, r5, 0x3cu) ||
                    DS_FIELD_R(s32, obj, 0xb4u) != DS_FIELD_R(s32, r5, 0x40u) ||
                    DS_FIELD_R(s32, obj, 0xb8u) != DS_FIELD_R(s32, r5, 0x44u)) {
                    vec_copy(obj + 0xb0u, r5 + 0x3cu);
                    DS_FIELD_W(u8, obj, 0xd1u, 1u);
                }
                func_02039e5c(r5);
            } else {
                s32 dt      = func_0201aaec();
                u32 elap    = (u32) (0x32 - cnt) << (u32) dt;
                s32 t_fx    = (s32) (elap >> 31) + (s32) (((s64) 0x51eb851f * (s32) elap) >> 36);
                s32 l1      = DS_FIELD_R(s32, r5, 0x64u);
                s32 l2      = DS_FIELD_R(s32, r5, 0x68u);
                s32 cur_len = l1 + fx_mul(l2 - l1, t_fx);
                u16 ang     = (u16) (fx_mul((s32) DS_FIELD_R(s16, r5, 0x60u) << 12, t_fx) >> 12);
                s32 idx     = (s32) ang >> 4;
                s32 cos_v   = DS_PTR(const s16, DS_ADDR(data_020f88c4))[idx * 2 + 1];
                s32 sin_v   = DS_PTR(const s16, DS_ADDR(data_020f88c4))[idx * 2];
                ds_ptr sp_100 = sp_va + 0x100u;
                ds_ptr sp_88  = sp_va + 0x88u;
                s32 vx = DS_FIELD_R(s32, r5, 0x48u);
                s32 vy = DS_FIELD_R(s32, r5, 0x4cu);
                s32 vz = DS_FIELD_R(s32, r5, 0x50u);
                s32 kx = DS_FIELD_R(s32, r5, 0x54u);
                s32 ky = DS_FIELD_R(s32, r5, 0x58u);
                s32 kz = DS_FIELD_R(s32, r5, 0x5cu);
                s64 kdotv64;
                s32 one_minus_c, kdotv;
                s32 rx, ry, rz;
                ds_ptr a, v, obj;
                ds_ptr sp_94 = sp_va + 0x94u;

                DS_FIELD_W(s32, sp_100, 0u, vx);
                DS_FIELD_W(s32, sp_100, 4u, vy);
                DS_FIELD_W(s32, sp_100, 8u, vz);
                func_02039eec(sp_88, r5 + 0x54u, sp_100);

                kdotv64 = (s64) kz * vz + (s64) kx * vx + (s64) ky * vy;
                kdotv   = (s32) ((kdotv64 + 0x800) >> 12);
                one_minus_c = fx_mul(0x1000 - cos_v, kdotv);

                rx = fx_mul(vx, cos_v) + fx_mul(kx, one_minus_c) + fx_mul(DS_FIELD_R(s32, sp_88, 0u), sin_v);
                ry = fx_mul(vy, cos_v) + fx_mul(ky, one_minus_c) + fx_mul(DS_FIELD_R(s32, sp_88, 4u), sin_v);
                rz = fx_mul(vz, cos_v) + fx_mul(kz, one_minus_c) + fx_mul(DS_FIELD_R(s32, sp_88, 8u), sin_v);

                a  = DS_FIELD_R(ds_ptr, r5, 0x14u);
                rx = fx_mul(rx, cur_len) + DS_FIELD_R(s32, a, 0xb0u);
                ry = fx_mul(ry, cur_len) + DS_FIELD_R(s32, a, 0xb4u);
                rz = fx_mul(rz, cur_len) + DS_FIELD_R(s32, a, 0xb8u);
                DS_FIELD_W(s32, sp_100, 0u, rx);
                DS_FIELD_W(s32, sp_100, 4u, ry);
                DS_FIELD_W(s32, sp_100, 8u, rz);

                v = DS_FIELD_R(ds_ptr, r5, 0x1cu);
                DS_FIELD_W(s32, sp_94, 0u, rx + DS_FIELD_R(s32, r5, 0x30u));
                DS_FIELD_W(s32, sp_94, 4u, ry + DS_FIELD_R(s32, r5, 0x34u));
                DS_FIELD_W(s32, sp_94, 8u, rz + DS_FIELD_R(s32, r5, 0x38u));
                vec_copy(v + 0x1bcu, sp_94);
                func_02001b28(v);

                obj = DS_FIELD_R(ds_ptr, r5, 4u);
                if (DS_FIELD_R(s32, obj, 0xb0u) != rx ||
                    DS_FIELD_R(s32, obj, 0xb4u) != ry ||
                    DS_FIELD_R(s32, obj, 0xb8u) != rz) {
                    vec_copy(obj + 0xb0u, sp_100);
                    DS_FIELD_W(u8, obj, 0xd1u, 1u);
                }
            }
            break;
        }
        default:
            break;
    }

    ds_stack_restore(mark);
}
