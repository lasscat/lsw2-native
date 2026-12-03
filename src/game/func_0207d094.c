/* Converted from lsw2-cpp (func_0207d094) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad_0[0xa0];
    s32 f_a0;
    ds_ptr f_a4;} Obj;

void func_0207d094(ds_ptr a0_va) {
    Obj *a0 = (a0_va != 0u) ? DS_PTR(Obj, a0_va) : NULL;
    u32 i;
    u32 j;
    u32 flag;
    ds_ptr rec;
    u32 *e;

    rec = DS_ADDR(data_020effa0);
    j   = 5;
    for (i = 0; i < 8; i++) {
        u32 v = DS_ADDR(data_02104d5c)[i + 2];
        flag  = 0;
        if (v < 100) {
            {
                u16 jv = (u16) j;
                j++;
                a0->f_a0 += func_02068e34(a0->f_a0, *(s16 *) (rec + 6), *(s16 *) (rec + 8), jv, (u8 *) a0 + 0x30,
                                          DS_ADDR(data_020ef57c) + v * 24 + 8, 2);
            }
            e    = a0->f_a4[i];
            e[5] = (e[5] & ~0xf000u) | 0xf000u;
            flag = 1;
        }
        rec += 12;
        e = a0->f_a4[i];
        if (flag) {
            e[2] |= 1;
        } else {
            e[2] &= ~1u;
        }
    }
}
