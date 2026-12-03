/* Converted from lsw2-cpp (func_0200fb50) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0200fb50 (76 bytes).
 * Names and types are inferred from the binary.
 */
void func_0200fb50(s32 arg0) {
    void *temp_r1;
    void *var_r2;

    var_r2 = DS_FIELD_R(ds_ptr, (DS_ADDR(data_021019f4) + DS_GLOBAL(s32, data_027e02a4) * 0x38), 4);
    if (var_r2 == NULL) {
        return;
    }
    do {
        temp_r1                      = DS_FIELD_R(ds_ptr, var_r2, 0);
        DS_FIELD_W(s32, temp_r1, 8, (s32) (DS_FIELD_R(s32, temp_r1, 8) & ~arg0));
        var_r2                       = DS_FIELD_R(ds_ptr, var_r2, 4);
    } while (var_r2 != NULL);
}
