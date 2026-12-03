/* Converted from lsw2-cpp (func_020bbac0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020bbac0(void) {
    s32 var_r2;
    void *var_r1;

    var_r2 = 0;
    var_r1 = DS_FIELD_R(ds_ptr, DS_ADDR(data_021111ec), 0x5AC);
    if (var_r1 == NULL) {
        return;
    }
    do {
        DS_FIELD_W(s32, var_r1, 0x4C, var_r2);
        DS_FIELD_W(s32, var_r1, 0x48, 0);
        var_r1                         = DS_FIELD_R(ds_ptr, var_r1, 0x90);
        var_r2 += 1;
    } while (var_r1 != NULL);
}
