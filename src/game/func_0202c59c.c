/* Converted from lsw2-cpp (func_0202c59c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0202c59c (60 bytes).
 * Names and types are inferred from the binary.
 */

s32 func_0202c59c(ds_ptr arg0, s32 arg1, s32 arg2) {
    if (((DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 0x20), 8) & 0x803) == 1) && (DS_FIELD_R(s32, arg0, 0x24) != 0)) {
        return func_0202d7c0(DS_FIELD_R(s32, arg0, 0x24), arg1, arg2);
    }
    return 0;
}
