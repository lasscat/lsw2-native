/* Converted from lsw2-cpp (func_0202ca04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u16 func_0202ca04(ds_ptr arg0, ds_ptr arg1) {
    u16 var_r4 = 0;
    void *var_r1;

    if (arg1 == NULL) {
        return 0;
    }
    var_r1 = DS_FIELD_R(ds_ptr, arg1, 8);
    if (var_r1 != NULL) {
        if (var_r1 != NULL) {
            var_r1 = (void *) ((s8 *) var_r1 - 4);
        }
        var_r4 += func_0202ca04(arg0, var_r1);
    }
    if (DS_FIELD_R(ds_ptr, arg1, 0x10) != 0) {
        var_r4 += func_0202ca04(arg0, DS_FIELD_R(ds_ptr, arg1, 0x10));
    }
    return (u16) (var_r4 + 1);
}
