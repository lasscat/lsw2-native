/* Converted from lsw2-cpp (func_0205d6d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0205d6d0 (40 bytes).
 * Names and types are inferred from the binary.
 */
u16 func_0205d6d0(ds_ptr arg0, ds_ptr arg1) {
    u16 count;

    count = 0;
    if (arg1 == NULL) {
        return 0;
    }
    do {
        count += 1;
        arg1 = DS_FIELD_R(ds_ptr, arg1, 4);
    } while (arg1 != NULL);
    return count;
}
