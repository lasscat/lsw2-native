/* Converted from lsw2-cpp (func_0205a2a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0205a2a8 (160 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_0205a2a8(ds_ptr arg0) {
    switch ((s32) DS_FIELD_R(u16, arg0, 6)) {
        case 0x8:
        default:
            return 0;
        case 0x10:
            return 1;
        case 0x20:
            return 2;
        case 0x40:
            return 3;
        case 0x80:
            return 4;
        case 0x100:
            return 5;
        case 0x200:
            return 6;
        case 0x400:
            return 7;
    }
}
