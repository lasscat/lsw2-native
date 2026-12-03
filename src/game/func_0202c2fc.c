/* Converted from lsw2-cpp (func_0202c2fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0202c2fc(ds_ptr arg0) {
    void *temp_r0;
    void *temp_r2;
    void *var_r5;
    void *var_r6;

    var_r6 = DS_FIELD_R(ds_ptr, arg0, 4);
    if (var_r6 != NULL) {
        var_r6 -= 4;
    }
    var_r5 = var_r6;
    if (var_r6 == NULL) {
        return;
    }
    do {
        temp_r0                       = func_0202c710(arg0, var_r6, var_r5, 0);
        temp_r2                       = DS_FIELD_R(ds_ptr, var_r5, 4);
        var_r5                        = temp_r0;
        DS_FIELD_W(u8, temp_r2, 0xC, (u8) (DS_FIELD_R(u8, temp_r2, 0xC) | 1));
    } while (temp_r0 != NULL);
}
