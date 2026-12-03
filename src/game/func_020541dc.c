/* Converted from lsw2-cpp (func_020541dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 x;
    u8 y;
    u8 cols;
    u8 rows;} P4;

void func_020541dc(ds_ptr src, s32 srcWidth, ds_ptr dst, s32 shift, s32 p, ds_ptr hdr_va, u32 add, u32 add2, u32 add3) {
    s16 *hdr = (hdr_va != 0u) ? DS_PTR(s16, hdr_va) : NULL;
    s32 j;
    s32 i;
    u16 *d;
    u16 *s;
    s32 srcSkip;
    s32 dstSkip;

    dstSkip = (16 << shift) - p.cols;
    srcSkip = srcWidth - p.cols;
    d       = dst + hdr[1] * (16 << shift) + hdr[0];
    s       = src + p.y * srcWidth + p.x;
    for (i = 0; i < p.rows; i++) {
        for (j = 0; j < p.cols; j++) {
            *d = add + (*s + (add2 << 12));
            d++;
            s++;
        }
        d += dstSkip;
        s += srcSkip;
    }
}
