/* Converted from lsw2-cpp (func_0205427c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 x;
    u8 y;
    u8 cols;
    volatile u8 rows;} M2C_P4;

void func_0205427c(ds_ptr src_va, s32 n, s32 base, s32 shift, s32 p, ds_ptr hdr_va, u32 add) {
    u8 *src = (src_va != 0u) ? DS_PTR(u8, src_va) : NULL;
    s16 *hdr = (hdr_va != 0u) ? DS_PTR(s16, hdr_va) : NULL;
    u8 cols;
    s32 j;
    u8 *dst;
    s32 stride;
    s32 i;
    u8 rows;
    s32 pos;
    stride = 16 << shift;
    pos    = base + hdr[1] * stride;
    pos += hdr[0];
    cols = p.cols;
    rows = p.rows;
    for (i = rows; i > 0; i--) {
        j   = cols;
        dst = (u8 *) (pos & ~1);
        while (j > 0) {
            if (pos & 1) {
                u16 v        = *(u16 *) dst;
                *(u16 *) dst = (u16) ((v & 0xff) | ((src[0] << 8) + add));
            } else if (j == 1) {
                u16 v        = *(u16 *) dst;
                *(u16 *) dst = (u16) ((v & 0xff00) | (src[0] + add));
            } else {
                *(u16 *) dst = (u16) ((src[0] + add) | ((src[1] + add) << 8));
                pos++;
                src++;
                j--;
            }
            j--;
            dst += 2;
            pos++;
            src++;
        }
        pos += stride - n;
    }
}
