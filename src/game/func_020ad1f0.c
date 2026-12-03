/* Converted from lsw2-cpp (func_020ad1f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020ad1f0 (40 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_020ad1f0(ds_ptr arg0) {
    u16 v;
    s32 count;
    s32 i;

    v     = DS_FIELD_R(u16, arg0, 0x66);
    count = 0;
    i     = 0;
    do {
        if (v & (1 << i)) {
            count += 1;
        }
        i += 1;
    } while (i < 16);
    return count;
}
