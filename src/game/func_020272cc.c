/* Converted from lsw2-cpp (func_020272cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020272cc (40 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_020272cc(ds_ptr object) {
    int count = DS_FIELD_R(u8, object, 0x55);
    int index = DS_FIELD_R(u8, object, 0x56);
    if ((s32) index < count - 1) {
        DS_FIELD_W(u8, object, 0x56, index + 1);
        return 1;
    }
    return 0;
}
