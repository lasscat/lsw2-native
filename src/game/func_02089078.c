/* Converted from lsw2-cpp (func_02089078) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02089078 (388 bytes).
 *
 * arg0 points at an array of 24-byte items.  A parallel table of 10-byte
 * records starts at arg0 + 0x2800; each record holds a signed short at
 * +0xc4, another one at +0xc6 and a signed byte flag at +0xcc.
 */

typedef struct {
    u32 f00, f04, f08, f0c;
    u8 f10, f11, f12, f13, f14;} Item;

void func_02089078(ds_ptr arg0, s32 arg1) {
    u16 count = 0;
    u8 i;
    u16 j;

    if (arg1 < 6) {
        s16 a = DS_FIELD_R(s16, arg0, (u32)(arg1 + 1) * 10u + 0x28C4u);
        if (a != 0) {
            s16 b = DS_FIELD_R(s16, arg0, (u32)arg1 * 10u + 0x28C6u);
            if (a <= b) {
                count = (u16) (b - a + 1);
            }
        }
    }
    if (count == 0) {
        return;
    }
    for (i = 6; i > arg1; i--) {
        ds_ptr rec = arg0 + (u32)i * 10u + 0x2800u;
        if (DS_FIELD_R(s8, rec, 0xCC) == -1) {
            continue;
        }
        for (j = 0; j < count; j++) {
            ds_ptr src_addr = arg0 + (u32)(j + DS_FIELD_R(s16, rec, 0xC4)) * 24u;
            ds_ptr dst_addr = arg0 + (u32)(j + DS_FIELD_R(s16, rec, 0xC6)) * 24u;
            u32 *d = DS_PTR(u32, dst_addr);
            u32 *s = DS_PTR(u32, src_addr);
            Item *src = DS_PTR(Item, src_addr);
            Item *dst = DS_PTR(Item, dst_addr);
            if (dst_addr != src_addr) {
                d[0] = s[0];
                d[1] = s[1];
                d[2] = s[2];
            }
            d[3]     = s[3];
            dst->f10 = src->f10;
            dst->f11 = src->f11;
            dst->f12 = src->f12;
            dst->f13 = src->f13;
            dst->f14 = src->f14;
            func_020891fc((s32) src_addr);
        }
        DS_FIELD_W(s16, rec, 0xC6, (s16)(DS_FIELD_R(s16, rec, 0xC6) + count));
        DS_FIELD_W(s16, rec, 0xC4, (s16)(DS_FIELD_R(s16, rec, 0xC4) + count));
    }
}
