/* Converted from lsw2-cpp (func_02007e40) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02007e40 (108 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_02007e40(ds_ptr arg0) {
    switch (DS_FIELD_R(u16, arg0, 0x6F0) - 0xE9) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 7:
        case 8:
        case 10:
        case 11:
        case 12:
        case 13:
        case 15:
        case 16:
            return 1;
        case 1:
        case 5:
        case 6:
        case 9:
        case 14:
        default:
            return 0;
    }
}
