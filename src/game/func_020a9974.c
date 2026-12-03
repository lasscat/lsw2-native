/* Converted from lsw2-cpp (func_020a9974) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020a9974(ds_ptr arg0, s8 arg1, s8 arg2, s8 arg3) {
    s8 var_r1;

    DS_FIELD_W(s8, arg0, 0x2E0, arg1);
    DS_FIELD_W(s8, arg0, 0x2E1, arg2);
    DS_FIELD_W(s8, arg0, 0x2E2, arg1);
    if ((u32) arg1 <= (u32) arg2) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    DS_FIELD_W(s8, arg0, 0x2E8, var_r1);
    DS_FIELD_W(s8, arg0, 0x23C, 0);
    DS_FIELD_W(s8, arg0, 0x23E, 3);
    DS_FIELD_W(s8, arg0, 0x2E9, arg3);
}
