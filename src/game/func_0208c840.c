/* Converted from lsw2-cpp (func_0208c840) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0208c840 (72 bytes).
 * Names and types are inferred from the binary.
 */

u32 func_0208c840(ds_ptr arg0) {
    u32 total = 0;
    u32 i;

    for (i = 0; i < 0x10; i++) {
        total += func_0208c72c(arg0, i);
        if (func_0208c77c(arg0, i) != 0) {
            total += 1;
        }
    }
    return total;
}
