/* Converted from lsw2-cpp (func_0208d7d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 a;
    u8 b;
} Pair;

s32 func_0208d7d4(s32 arg0, s32 arg1) {
    const Pair *pairs = DS_PTR(const Pair, DS_ADDR(data_020f1fba));
    u32 temp_r0;
    u16 i;

    temp_r0 = func_0208d710((u16)arg0);
    i = 0;
    do {
        u8 a = pairs[i].a;
        if (((temp_r0 & (1u << a)) != 0u) && (((u32)arg1 & (1u << pairs[i].b)) != 0u)) {
            return 0;
        }
        if (((temp_r0 & (1u << pairs[i].b)) != 0u) && (((u32)arg1 & (1u << a)) != 0u)) {
            return 0;
        }
        i += 1;
    } while (pairs[i].a != 7u);
    return 1;
}
