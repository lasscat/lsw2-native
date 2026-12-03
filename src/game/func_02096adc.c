/* Converted from lsw2-cpp (func_02096adc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02096adc (48 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_02096adc(ds_ptr arg0, s32 arg1) {
    void *temp_r0;
    void *var_r3;

    var_r3 = DS_FIELD_R(ds_ptr, arg0, 4);
    while (var_r3 != NULL) {
        temp_r0 = DS_FIELD_R(ds_ptr, var_r3, 0);
        if (DS_FIELD_R(s32, temp_r0, 0x24) == arg1) {
            return temp_r0;
        }
        var_r3 = DS_FIELD_R(ds_ptr, var_r3, 4);
    }
    return NULL;
}
