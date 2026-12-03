/* Converted from lsw2-cpp (func_0205e310) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205e310(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr var_r1;

    var_r1                        = arg1;
    DS_FIELD_W(ds_ptr, var_r1, 8, (void *) DS_FIELD_R(ds_ptr, arg0, 0x18));
    if (var_r1 != NULL) {
        var_r1 += 4;
    }
    DS_FIELD_W(ds_ptr, arg0, 0x18, var_r1);
    DS_FIELD_W(u16, arg0, 0x1E, (u16) (DS_FIELD_R(u16, arg0, 0x1E) + 1));
}
