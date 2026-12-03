/* Converted from lsw2-cpp (func_02075740) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02075740 (68 bytes).
 * Names and types are inferred from the binary.
 */

ds_ptr func_02075740(ds_ptr arg0) {
    volatile u8 tmp;

    if (DS_FIELD_R(s32, arg0, 0) != 0) {
        s32 size;

        size                               = DS_FIELD_R(s32, arg0, 4);
        tmp                                = 0;
        DS_FIELD_W(s32, arg0, 4, DS_FIELD_R(s32, arg0, 4) - size);
        func_0205e84c(DS_FIELD_R(s32, arg0, 0));
    }
    return arg0;
}
