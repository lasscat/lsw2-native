/* Converted from lsw2-cpp (func_02088f00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02088f00(void) {
    u16 var_r0;
    void *temp_r1;
    void *var_r2;

    var_r0 = 0;
    var_r2 = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 4);
    if (var_r2 == NULL) {
        return 0;
    }
    do {
        temp_r1 = DS_FIELD_R(ds_ptr, var_r2, 0);
        var_r2  = DS_FIELD_R(ds_ptr, var_r2, 4);
        if ((DS_FIELD_R(s32, temp_r1, 0x28) & 1) != 1) {
            var_r0 += 1;
        }
    } while (var_r2 != NULL);
    return (s32) var_r0;
}
