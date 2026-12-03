/* Converted from lsw2-cpp (func_02060a78) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02060a78 (204 bytes).
 *
 * Builds 2x2 rotation/scale matrices (12 bit fixed point) from an array of
 * 6 byte entries { s16 sx, s16 sy, u16 angle } and stores the four
 * results to the destination, `stride` bytes apart.
 *
 * The only caller (func_02060a2c) passes dst = 0x07000006 + n * 0x400 with
 * stride 8, i.e. the PA/PB/PC/PD slots of the OAM affine parameter groups.
 * DS_ADDR(data_020f88c4) holds interleaved { sin, cos } s16 pairs indexed by
 * (angle >> 4) * 2.
 */
typedef struct {
    s16 sx;
    s16 sy;
    u16 angle;} Scale;

enum {
    FX_SHIFT = 12,
    FX_HALF  = 0x800
};

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + FX_HALF) >> FX_SHIFT);
}

void func_02060a78(ds_ptr src_va, ds_ptr dst, s32 count, s32 stride) {
    Scale *src  = (src_va != 0u) ? DS_PTR(Scale, src_va) : NULL;
    s16 *table  = DS_PTR(s16, DS_ADDR(data_020f88c4));
    s16 sx;
    s16 sy;
    s16 c;
    s16 s;
    s32 idx;
    s32 i;

    for (i = 0; i < count; i++, src++) {
        sx  = src->sx;
        sy  = src->sy;
        idx = (src->angle >> 4) * 2;
        DS_FIELD_W(s16, dst, 0, (s16) fx_mul(c = table[idx + 1], sx));
        dst = dst + (u32) stride;
        s = table[idx];
        DS_FIELD_W(s16, dst, 0, (s16) fx_mul(s, sx));
        dst = dst + (u32) stride;
        DS_FIELD_W(s16, dst, 0, (s16) fx_mul(-s, sy));
        dst = dst + (u32) stride;
        DS_FIELD_W(s16, dst, 0, (s16) fx_mul(c, sy));
        dst = dst + (u32) stride;
    }
}
