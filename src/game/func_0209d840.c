/* Converted from lsw2-cpp (func_0209d840) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s16 func_0209d840(ds_ptr a0_va, u8 a1, u32 a2) {
    s8 *a0 = (a0_va != 0u) ? DS_PTR(s8, a0_va) : NULL;
    s16 buf[3] = {0};
    u16 i;
    u8 j;

    func_0205e624(ds_host_to_va(buf), -1, 6);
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
    if (buf[a2] == -1) {
        return -1;
    }
    return buf[a2] + 301;
}
