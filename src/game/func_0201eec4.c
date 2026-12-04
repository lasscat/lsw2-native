/*
 * Pure native C11 rewrite of func_0201eec4 (0x0201eec4).
 * ARM disassembly (func_0201eec4.s):
 *   2D XZ squared distance check: returns 1 iff (a->x - b->x)^2 + (a->z - b->z)^2
 *   < radius^2 (64-bit smull/smlal arithmetic, sign bit of diff).
 */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0201eec4(ds_ptr a, ds_ptr b, s32 radius) {
    s32 dx = (s32)((u32)DS_FIELD_R(s32, a, 0x0) - (u32)DS_FIELD_R(s32, b, 0x0));
    s32 dz = (s32)((u32)DS_FIELD_R(s32, a, 0x8) - (u32)DS_FIELD_R(s32, b, 0x8));
    u64 dist_sq = (u64)((s64)dx * (s64)dx) + (u64)((s64)dz * (s64)dz);
    u64 rad_sq = (u64)((s64)radius * (s64)radius);
    u64 diff = dist_sq - rad_sq;
    return (s32)(diff >> 63);
}
