/* Converted from lsw2-cpp (func_020addf0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020addf0 (116 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_020addf0(s32 arg0) {
    s32 var_r6;

    var_r6 = DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x14);
    while ((DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x48) != arg0) &&
           (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x30) == 0) && (var_r6 > 0)) {
        OS_SpinWait(0x101D0);
        var_r6 -= 1;
    }
    if ((DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x30) != 0) || (var_r6 == 0)) {
        return 0;
    }
    return 1;
}
