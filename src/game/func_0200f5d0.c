/*
 * Pure native C11 rewrite of func_0200f5d0 (0x0200f5d0).
 * ARM disassembly (func_0200f5d0.s):
 *   3D squared distance check: writes (u32)(dist_sq >> 12) to *out_dist_sq and
 *   returns 1 iff dist_sq < radius^2 (64-bit smull/smlal arithmetic, sign bit of diff).
 */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0200f5d0(ds_ptr a, ds_ptr b, s32 radius, ds_ptr out_dist_sq) {
    s32 dx = (s32)((u32)DS_FIELD_R(s32, a, 0x0) - (u32)DS_FIELD_R(s32, b, 0x0));
    s32 dy = (s32)((u32)DS_FIELD_R(s32, a, 0x4) - (u32)DS_FIELD_R(s32, b, 0x4));
    s32 dz = (s32)((u32)DS_FIELD_R(s32, a, 0x8) - (u32)DS_FIELD_R(s32, b, 0x8));
    u64 dist_sq = (u64)((s64)dx * (s64)dx) + (u64)((s64)dy * (s64)dy) + (u64)((s64)dz * (s64)dz);
    u64 rad_sq = (u64)((s64)radius * (s64)radius);
    u64 diff = dist_sq - rad_sq;
    DS_FIELD_W(u32, out_dist_sq, 0x0, (u32)(dist_sq >> 12));
    return (s32)(diff >> 63);
}
