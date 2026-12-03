/* Converted from lsw2-cpp (func_02010c0c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02010c0c (72 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_02010c0c(ds_ptr arg0, s32 arg1) {
    s32 count;
    u16 *base;
    s32 i;
    u8 *p;
    count = DS_FIELD_R(u16, arg0, 6);
    base  = DS_FIELD_R(ds_ptr, arg0, 0);
    i     = 0;
    if (count > 0) {
        p = (u8 *) base;
        do {
            if (arg1 == DS_FIELD_R(u16, p, 0)) {
                return (i * 0xA) + (s32) base;
            }
            i++;
            p += 0xA;
        } while (i < count);
    }
    return 0;
}
