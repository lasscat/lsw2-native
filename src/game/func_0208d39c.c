/* Converted from lsw2-cpp (func_0208d39c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208d39c(ds_ptr arg0, s32 arg1) {
    void *var_r4;

    var_r4 = DS_FIELD_R(ds_ptr, arg0, 4);
    if (var_r4 == NULL) {
        return;
    }
loop_2:
    if (DS_FIELD_R(s32, var_r4, 0) == arg1) {
        func_0205e84c(arg1);
        func_0205d4c8(arg0, var_r4);
        return;
    }
    var_r4 = DS_FIELD_R(ds_ptr, var_r4, 4);
    if (var_r4 == NULL) {
        return;
    }
    goto loop_2;
}
