/* Converted from lsw2-cpp (func_02017e3c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02017e3c (76 bytes).
 * Names and types are inferred from the binary.
 */
void func_02017e3c(ds_ptr arg0) {
    s32 var_r1;

    if (!((DS_FIELD_R(u8, arg0, 0x88) != 0xFF) && (DS_FIELD_R(u8, arg0, 0x89) != 0))) {
        var_r1 = 0;
    } else {
        var_r1 = 1;
    }
    if (var_r1 == 0) {
        return;
    }
    func_0206769c(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4) + 0x28,
                  DS_FIELD_R(u8, arg0, 0x88), DS_FIELD_R(u8, arg0, 0x89));
}
