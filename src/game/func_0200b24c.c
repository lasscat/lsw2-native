/* Converted from lsw2-cpp (func_0200b24c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0200b24c (52 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_0200b24c(ds_ptr arg0) {
    ds_ptr var_r2;
    ds_ptr var_r1;

    var_r2 = DS_FIELD_R(ds_ptr, arg0, 0);
    if (var_r2 == 0u) {
        return arg0;
    }
    var_r1 = DS_FIELD_R(ds_ptr, var_r2, 0);
    if (var_r1 != arg0) {
        do {
            var_r2 = var_r1 + 4u;
            var_r1 = DS_FIELD_R(ds_ptr, var_r1, 4);
        } while (var_r1 != arg0);
    }
    DS_FIELD_W(ds_ptr, var_r2, 0, DS_FIELD_R(ds_ptr, arg0, 4));
    return arg0;
}
