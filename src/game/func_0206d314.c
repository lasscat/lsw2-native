/* Converted from lsw2-cpp (func_0206d314) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0206d314 (32 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_0206d314(ds_ptr object, s32 mode) {
    if (mode == 1) {
        DS_FIELD_W(u8, object, 0x8c, 1);
        return 1;
    }
    return 0;
}
