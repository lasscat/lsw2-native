/* Converted from lsw2-cpp (func_020aaa08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020aaa08 (64 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_020aaa08(ds_ptr arg0, s32 arg1, s32 arg2) {
    void *temp_r0;
    void *var_ip;

    var_ip = DS_FIELD_R(ds_ptr, arg0, 0x398);
    if (var_ip != NULL) {
        do {
            temp_r0 = DS_FIELD_R(ds_ptr, var_ip, 0);
            if ((temp_r0 != NULL) && (DS_FIELD_R(u8, temp_r0, 0x28) == arg1) && (DS_FIELD_R(u8, temp_r0, 0x29) == arg2)) {
                return temp_r0;
            }
            var_ip = DS_FIELD_R(ds_ptr, var_ip, 4);
        } while (var_ip != NULL);
    }
    return NULL;
}
