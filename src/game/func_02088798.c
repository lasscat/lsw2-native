/* Converted from lsw2-cpp (func_02088798) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02088798(ds_ptr arg0, s32 arg1) {
    s32 var_r2;

    var_r2 = 4;
    switch (arg1) {                                 /* irregular */
        case 0:
            var_r2 = 0;
            break;
        case 1:
            var_r2 = 1;
            break;
        case 2:
            if (DS_FIELD_R(u8, arg0, 0x14) != 0) {
                var_r2 = 3;
            } else {
                var_r2 = 2;
            }
            break;
    }
    return var_r2;
}
