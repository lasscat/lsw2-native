/* Converted from lsw2-cpp (func_0205ccd4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0205ccd4 (36 bytes).
 * Names and types are inferred from the binary.
 */
void func_0205ccd4(ds_ptr arg0) {
    u32 i;
    for (i = 0; i < 5; i++) {
        ds_ptr p = DS_PTR(ds_ptr, arg0)[i];
        if (p != 0u) {
            DS_FIELD_W(u8, p, 0x26, 0);
        }
    }
}
