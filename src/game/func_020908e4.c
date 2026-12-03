/* Converted from lsw2-cpp (func_020908e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020908e4 (36 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_020908e4(ds_ptr object, s32 index) {
    s32 value                      = OS_GetTick(object, index);
    u8 *entry                      = object + index * 16;
    DS_FIELD_W(s32, entry, 0x428, value);
    DS_FIELD_W(u8, entry, 0x435, 1);
    return 1;
}
