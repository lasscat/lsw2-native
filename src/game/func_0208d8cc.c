/* Converted from lsw2-cpp (func_0208d8cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 a;
    u8 b;} Pair;

u32 func_0208d8cc(u16 arg0, u16 arg1) {
    u16 i;
    u16 j;
    u16 k;
    u16 m;
    u16 j2;
    s16 a;
    s16 b;

    for (i = 0; i < 4; i++) {
        a = -1;
        for (j = 0; DS_ADDR(data_020ff4cc)[i][j] != 0x28; j++) {
            if (arg0 == DS_ADDR(data_020ff4cc)[i][j]) {
                a = i;
                break;
            }
        }
        for (k = 0; k < 7; k++) {
            b = -1;
            for (j2 = 0; DS_ADDR(data_020ff4dc)[k][j2] != 0xFA; j2++) {
                if (arg1 == DS_ADDR(data_020ff4dc)[k][j2]) {
                    b = k;
                    break;
                }
            }
            if (a != -1 && b != -1) {
                m = 0;
                do {
                    if (a == DS_ADDR(data_020f1f9c)[m].a && b == DS_ADDR(data_020f1f9c)[m].b) {
                        return 0;
                    }
                    m++;
                } while (DS_ADDR(data_020f1f9c)[m].a != 4);
            }
        }
    }
    return 1;
}
