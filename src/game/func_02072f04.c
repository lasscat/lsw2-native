/* Converted from lsw2-cpp (func_02072f04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02072f04 (44 bytes).
 * Names and types are inferred from the binary.
 */
void func_02072f04(void) {
    s32 i = 0;
    do {
        if (DS_ADDR(data_02104d34)[i] != 0) {
            DS_ADDR(data_02104d34)[i] = 0;
        }
        i += 1;
    } while (i < 3);
}
