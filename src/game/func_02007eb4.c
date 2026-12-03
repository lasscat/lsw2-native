/* Converted from lsw2-cpp (func_02007eb4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Squared distance of two fixed point positions, square rooted in hardware:
 * the 64 bit sum of squares is written to the CP as a 32.32 value (<< 2),
 * the square root is started, and the result is halved. */
void func_02007eb4(ds_ptr out_va, ds_ptr a1_va, ds_ptr a2_va) {
    u32 *out = DS_PTR(u32, out_va);
    s32 *a1  = DS_PTR(s32, a1_va);
    s32 *a2  = DS_PTR(s32, a2_va);
    s32 dz   = a1[2] - a2[2];
    s32 dx   = a1[0] - a2[0];
    s64 d    = (s64)dx * dx;
    d += (s64)dz * dz;
    DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
    DS_MMIO_W64(DS_REG_SQRT_PARAM, (u64)d << 2);
    while (DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) {
    }
    *out = (DS_MMIO_R32(DS_REG_SQRT_RESULT) + 1u) / 2u;
}
