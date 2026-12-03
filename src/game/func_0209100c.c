/* Converted from lsw2-cpp (func_0209100c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 e[7];} A7;

void func_0209100c(ds_ptr arg0, s32 arg1) {
    volatile u16 head;
    A7 v;
    u32 i;

    v    = DS_GLOBAL(A7, data_020f50ce);
    head = DS_GLOBAL(u16, data_020f50cc);

    if (arg1 != 0) {
        for (i = 0; i < 7; i++) {
            func_0205ab1c(v.e[i]);
        }
        func_020b938c(head);
    } else {
        for (i = 0; i < 7; i++) {
            func_0205ab6c(v.e[i]);
        }
        func_020b93e0(head);
    }
}
