/* Converted from lsw2-cpp (func_02067b7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02067b7c (68 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_02067b7c(ds_ptr arg0, u32 arg1) {
    s32 sum;
    u32 i;
    ds_ptr p;

    sum = 0;
    if (arg1 == 0) {
        goto ret;
    }
    p = DS_FIELD_R(ds_ptr, arg0, 0);
    for (i = 0; i < arg1; i++) {
        sum += DS_FIELD_R(u8, p, 4);
        p = (ds_ptr)((u32)p + 1u);
    }
ret:
    return DS_FIELD_R(s32, arg0, 4) + sum;
}
