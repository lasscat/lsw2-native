/* Converted from lsw2-cpp (func_0205d6a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0205d6a0 (48 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_0205d6a0(ds_ptr arg0, s32 arg1) {
    void *p   = DS_FIELD_R(ds_ptr, arg0, 4);
    void *ret = NULL;

    if (p == NULL) {
        return ret;
    }
    do {
        if (DS_FIELD_R(s32, p, 0) == arg1) {
            ret = p;
            break;
        }
        p = DS_FIELD_R(ds_ptr, p, 4);
    } while (p != NULL);
    return ret;
}
