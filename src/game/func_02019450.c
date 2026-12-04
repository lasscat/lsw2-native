/* Converted from lsw2-cpp (func_02019450) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02019450 (72 bytes).
 * Names and types are inferred from the binary.
 */

void func_02019450(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr temp_r1;

    if (DS_FIELD_R(u8, arg0, 0x1C1) != 0) {
        return;
    }
    if ((DS_FIELD_R(s32, arg0, 8) & 2) == 2) {
        return;
    }
    temp_r1 = DS_FIELD_R(ds_ptr, arg1, 0);
    if (temp_r1 == 0) {
        return;
    }
    if (DS_FIELD_R(u8, arg0, 0x1C2) != 0) {
        func_02018e74(arg0, temp_r1);
    } else {
        func_02018cf4(arg0, temp_r1);
    }
}
