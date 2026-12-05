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
    ds_ptr d;
    ds_ptr s;
    s32 srcSkip;
    s32 dstSkip;
    u32 pval = (u32)p;
    u8 px = (u8)pval;
    u8 py = (u8)(pval >> 8);
    u8 pcols = (u8)(pval >> 16);
    u8 prows = (u8)(pval >> 24);

    dstSkip = (16 << shift) - (s32)pcols;
    srcSkip = srcWidth - (s32)pcols;
    d       = dst + (u32)hdr[1] * (u32)(16 << shift) + (u32)hdr[0];
    s       = src + (u32)py * (u32)srcWidth + (u32)px;
    for (i = 0; i < (s32)prows; i++) {
        for (j = 0; j < (s32)pcols; j++) {
            DS_FIELD_W(u16, d, 0, add + (DS_FIELD_R(u16, s, 0) + (add2 << 12)));
            d += 2;
            s += 2;
        }
        d += (u32)dstSkip * 2;
        s += (u32)srcSkip * 2;
    }
}
