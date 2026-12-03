/* Converted from lsw2-cpp (func_02053964) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02053964 (100 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_02053964(ds_ptr arg0) {
    s32 temp_r2;

    temp_r2 = DS_FIELD_R(s32, (DS_ADDR(data_02101b78) + (DS_FIELD_R(s32, arg0, 0) << 5)), 4) & 7;
    return ((temp_r2 == 3) && ((s32) DS_FIELD_R(s32, arg0, 4) >= 3)) ||
           ((temp_r2 == 4) && ((s32) DS_FIELD_R(s32, arg0, 4) >= 3)) ||
           ((temp_r2 == 5) && ((s32) DS_FIELD_R(s32, arg0, 4) >= 2));
}
