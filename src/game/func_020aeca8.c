/* Converted from lsw2-cpp (func_020aeca8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020aeca8 (48 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_020aeca8(void) {
    s32 v;

    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0x26);
    v                                      = DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x20);
    if (v == 6) {
        return 1;
    }
    return v == 4;
}
