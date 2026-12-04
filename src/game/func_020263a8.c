/* Converted from lsw2-cpp (func_020263a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020263a8 (76 bytes).
 * Names and types are inferred from the binary.
 */

u8 func_020263a8(ds_ptr arg0) {
    u32 temp_r1 = DS_FIELD_R(u16, arg0, 0x212) - 0xBD;

    switch (temp_r1) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            return DS_FIELD_R(u8, arg0, 0x1BC);
        default:
            return func_02016c30(arg0);
    }
}
