/* Converted from lsw2-cpp (func_0208d8cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 func_0208d8cc(u16 arg0, u16 arg1) {
    u16 i;
    u16 j;
    u16 k;
    u16 m;
    u16 j2;
    s16 a;
    s16 b;

    for (i = 0; i < 4; i++) {
        ds_ptr tbl = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ff4cc), (u32) i << 2);
        a = -1;
        for (j = 0; DS_FIELD_R(u16, tbl, (u32) j << 1) != 0x28; j++) {
            if (arg0 == DS_FIELD_R(u16, tbl, (u32) j << 1)) {
                a = (s16) i;
                break;
            }
        }
        for (k = 0; k < 7; k++) {
            ds_ptr tbl2 = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ff4dc), (u32) k << 2);
            b = -1;
            for (j2 = 0; DS_FIELD_R(u16, tbl2, (u32) j2 << 1) != 0xFA; j2++) {
                if (arg1 == DS_FIELD_R(u16, tbl2, (u32) j2 << 1)) {
                    b = (s16) k;
                    break;
                }
            }
            if (a != -1 && b != -1) {
                m = 0;
                do {
                    if (a == DS_FIELD_R(u8, DS_ADDR(data_020f1f9c), (u32) m << 1) &&
                        b == DS_FIELD_R(u8, DS_ADDR(data_020f1f9c), ((u32) m << 1) + 1)) {
                        return 0;
                    }
                    m++;
                } while (DS_FIELD_R(u8, DS_ADDR(data_020f1f9c), (u32) m << 1) != 4);
            }
        }
    }
    return 1;
}
