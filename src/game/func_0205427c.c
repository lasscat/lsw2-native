/* Converted from lsw2-cpp (func_0205427c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 x;
    u8 y;
    u8 cols;
    volatile u8 rows;} M2C_P4;

void func_0205427c(ds_ptr src_va, s32 n, s32 base, s32 shift, s32 p, ds_ptr hdr_va, u32 add) {
    u8 cols;
    s32 j;
    ds_ptr dst_va;
    s32 stride;
    s32 i;
    u8 rows;
    s32 pos;

    stride = 16 << shift;
    pos    = (s32)((u32)base + (u32)DS_FIELD_R(s16, hdr_va, 0x2) * (u32)stride);
    pos    = (s32)((u32)pos + (u32)(u16)DS_FIELD_R(s16, hdr_va, 0x0));
    cols   = (u8)((u32)p >> 16);
    rows   = (u8)((u32)p >> 24);
    for (i = rows; i > 0; i--) {
        j      = cols;
        dst_va = (ds_ptr)((u32)pos & ~(u32)1);
        while (j > 0) {
            u8 b0 = DS_FIELD_R(u8, src_va, 0);
            if ((u32)pos & 1u) {
                u16 v = DS_FIELD_R(u16, dst_va, 0);
                v = (u16)((v & 0xff) | (((u32)b0 << 8) + add));
                DS_FIELD_W(u16, dst_va, 0, v);
            } else if (j == 1) {
                u16 v = DS_FIELD_R(u16, dst_va, 0);
                v = (u16)((v & 0xff00) | ((u32)b0 + add));
                DS_FIELD_W(u16, dst_va, 0, v);
            } else {
                u8 b1 = DS_FIELD_R(u8, src_va, 1);
                u16 v = (u16)(((u32)b0 + add) | (((u32)b1 + add) << 8));
                DS_FIELD_W(u16, dst_va, 0, v);
                pos    = (s32)((u32)pos + 1u);
                src_va = (ds_ptr)((u32)src_va + 1u);
                j--;
            }
            j--;
            dst_va = (ds_ptr)((u32)dst_va + 2u);
            pos    = (s32)((u32)pos + 1u);
            src_va = (ds_ptr)((u32)src_va + 1u);
        }
        pos = (s32)((u32)pos + (u32)(stride - n));
    }
}
