/* Converted from lsw2-cpp (func_0209d840) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s16 func_0209d840(ds_ptr a0_va, u8 a1, u32 a2) {
    s8 *a0 = (a0_va != 0u) ? DS_PTR(s8, a0_va) : NULL;
    ds_ptr mark   = ds_stack_mark();
    ds_ptr buf_va = ds_stack_alloc((u32) (3 * sizeof(s16)));
    s16 *buf      = DS_PTR(s16, buf_va);
    s16 res;
    u16 i;
    u8 j;

    buf[0] = 0;
    buf[1] = 0;
    buf[2] = 0;
    func_0205e624(buf_va, -1, 6);
    for (i = 0; i < 30; i++) {
        if (a0[i + 6] == a1) {
            u8 k;
            for (j = 0; j < 2; j++) {
                s16 v = buf[j];
                if (v == -1 || DS_FIELD_R(u16, DS_ADDR(data_020f7758), (u32)v << 1) < DS_FIELD_R(u16, DS_ADDR(data_020f7758), (u32)i << 1)) {
                    for (k = j; k < 1; k++) {
                        buf[k + 1] = buf[k];
                    }
                    buf[j] = i;
                    break;
                }
            }
        }
    }
    res = (buf[a2] == -1) ? (s16)-1 : (s16)(buf[a2] + 301);
    ds_stack_restore(mark);
    return res;
}
