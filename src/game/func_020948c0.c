/* Converted from lsw2-cpp (func_020948c0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020948c0 (52 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_020948c0(ds_ptr arg0) {
    void *temp_r0;
    void *var_r2;

    var_r2 = DS_FIELD_R(ds_ptr, arg0, 0x74);
    while (var_r2 != NULL) {
        temp_r0 = DS_FIELD_R(ds_ptr, var_r2, 0);
        if (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, temp_r0, 0xC), 1) != 0) {
            return temp_r0;
        }
        var_r2 = DS_FIELD_R(ds_ptr, var_r2, 4);
    }
    return NULL;
}
