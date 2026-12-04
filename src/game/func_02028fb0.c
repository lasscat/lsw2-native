/* Converted from lsw2-cpp (func_02028fb0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02028fb0 (184 bytes).
 *
 * Rotates a vector about the Y axis: the input vector is copied to the
 * output, then x and z are replaced by the fixed point (12 bit fraction)
 * rotation using the sine/cosine pair from the angle table. The angle is
 * passed in a one-halfword struct and indexed by its top 12 bits.
 *
 * The products are formed one statement at a ds_time(z*sin, x*cos, x*sin,
 * z*cos) and one temporary holds z*sin, then x*sin and finally the new z;
 * that statement sequence gives the original register allocation.
 */
typedef struct {
    s32 x;
    s32 y;
    s32 z;} V3;

void func_02028fb0(ds_ptr out_va, ds_ptr in_va, u16 ang) {
    V3 *out = (out_va != 0u) ? DS_PTR(V3, out_va) : NULL;
    V3 *in = (in_va != 0u) ? DS_PTR(V3, in_va) : NULL;
    s32 s;
    s32 c;
    s32 x;
    s32 z;
    s32 nx;
    s32 t;

    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    s      = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(ang >> 4) * 4);
    c      = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(ang >> 4) * 4 + 2);
    x      = out->x;
    z      = out->z;
    t      = (s32) (((s64) z * s + 0x800) >> 12);
    nx     = (s32) (((s64) x * c + 0x800) >> 12);
    nx += t;
    t      = (s32) (((s64) x * s + 0x800) >> 12);
    t      = (s32) (((s64) z * c + 0x800) >> 12) - t;
    out->x = nx;
    out->z = t;
}
