/* Converted from lsw2-cpp (func_0202c498) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0202c498 (104 bytes).
 * Names and types are inferred from the binary.
 */

void func_0202c498(ds_ptr arg0, s8 arg1) {
    void *var_r0;

    if (arg1 == 0xB) {
        if (DS_FIELD_R(ds_ptr, arg0, 0x1C) != NULL) {
            func_0205e84c();
        }
        DS_FIELD_W(ds_ptr, arg0, 0x1C, NULL);
        return;
    }
    if (DS_FIELD_R(ds_ptr, arg0, 0x1C) != NULL) {
        DS_FIELD_W(s8, DS_FIELD_R(ds_ptr, arg0, 0x1C), 8, arg1);
        return;
    }
    var_r0 = func_0205e80c(0xC, 1, 4);
    if (var_r0 != NULL) {
        var_r0 = func_0202cb90(var_r0, DS_FIELD_R(s32, arg0, 0x20), arg1);
    }
    DS_FIELD_W(ds_ptr, arg0, 0x1C, var_r0);
}
