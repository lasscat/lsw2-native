/* Converted from lsw2-cpp (func_02003970) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02003970 (40 bytes).
 * Names and types are inferred from the binary.
 */
u8 func_02003970(s32 unused, ds_ptr bytes_va) {
    u8 *bytes = (bytes_va != 0u) ? DS_PTR(u8, bytes_va) : NULL;
    u8 index = 0;
    if (bytes[index] == 0xfa) {
        return index;
    }
    do {
        ++index;
    } while (bytes[index] != 0xfa);
    return index;
}
