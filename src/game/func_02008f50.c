/* Converted from lsw2-cpp (func_02008f50) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02008f50(ds_ptr out_va, s32 a, ds_ptr b_va, ds_vec3 v) {
    ds_vec3 *out = DS_PTR(ds_vec3, out_va);
    ds_vec3 *b   = DS_PTR(ds_vec3, b_va);
    s64 t;
    s32 sqrt_val;
    s64 div_val;
    s32 scale;

    if (v.x == 0 && v.y == 0 && v.z == 0) {
        v.x = DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 0);
        v.y = DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 4);
        v.z = DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 8);
    } else {
        t = (s64)v.x * v.x;
        t += (s64)v.y * v.y;
        t += (s64)v.z * v.z;

        DS_MMIO_W16(DS_REG_DIVCNT, 2u);
        DS_MMIO_W64(DS_REG_DIV_NUMER, 1ULL << 56);
        DS_MMIO_W64(DS_REG_DIV_DENOM, (u64)t);

        DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
        DS_MMIO_W64(DS_REG_SQRT_PARAM, (u64)t << 2);

        while (DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) {
        }
        sqrt_val = (s32)DS_MMIO_R32(DS_REG_SQRT_RESULT);

        while (DS_MMIO_R16(DS_REG_DIVCNT) & 0x8000u) {
        }
        div_val = (s64)DS_MMIO_R64(DS_REG_DIV_RESULT);

        div_val *= sqrt_val;

        v.x = (s32)((div_val * v.x + (1LL << 44)) >> 45);
        v.y = (s32)((div_val * v.y + (1LL << 44)) >> 45);
        v.z = (s32)((div_val * v.z + (1LL << 44)) >> 45);
    }

    scale = FX_Div(a - b->y, v.y);

    out->x = 0;
    out->y = 0;
    out->z = 0;
    out->x = b->x + (s32)(((s64)scale * v.x + 0x800) >> 12);
    out->y = a;
    out->z = b->z + (s32)(((s64)scale * v.z + 0x800) >> 12);
}
