/* Converted from lsw2-cpp (func_0207094c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s16 a;
    s16 b;} Entry;

void func_0207094c(ds_ptr arg0, s32 arg1) {
    s32 i;
    ds_ptr table;

    for (i = arg1; i < 4; i++) {
        table = DS_ADDR(data_020edef2);
        func_02053c2c(arg0 + 0x28, (DS_PTR(Entry, table)[i].a - 5) / 8, (DS_PTR(Entry, table)[i].b - 5) / 8, 0x18, 3, 0);
    }
}
