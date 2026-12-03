/* Converted from lsw2-cpp (func_0204a880) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0204a880 (88 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_0204a880(ds_ptr arg0) {
    if (!(DS_GLOBAL(s32, data_027e02a8) & 0x40)) {
        if (DS_FIELD_R(u8, arg0, 0xC) == DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A)) {
            return 1;
        }
    } else {
        if ((s32) DS_FIELD_R(u8, arg0, 0xC) < func_02073034()) {
            return 1;
        }
    }
    return 0;
}
