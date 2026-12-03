/* Converted from lsw2-cpp (func_020105fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020105fc (72 bytes).
 * Names and types are inferred from the binary.
 */

void func_020105fc(ds_ptr arg0) {
    s32 sp0;
    u16 *p;

    do {
    } while (G3X_GetBoxTestResult(&sp0) != 0);
    p = (u16 *) (arg0 + 0x1A8);
    *p &= ~4;
    if (sp0 == 0) {
        *p |= 8;
    }
}
