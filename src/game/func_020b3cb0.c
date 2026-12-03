/* Converted from lsw2-cpp (func_020b3cb0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b3cb0(void) {
    s32 var_r6;
    ds_ptr temp_r1;

    for (var_r6 = 2; var_r6 >= 0; var_r6--) {
        temp_r1 = DS_ADDR(data_0210daf4)[var_r6 + 2];
        if ((temp_r1 != NULL) && (*(temp_r1 + 0x25) == 0)) {
            DS_GLOBAL(ds_ptr, data_0210daf0) = temp_r1;
            func_020b4080(var_r6);
        }
    }
    DS_GLOBAL(ds_ptr, data_0210daf0) = NULL;
}
