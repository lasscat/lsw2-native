/* Converted from lsw2-cpp (func_02037308) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02037308 (44 bytes).
 * func_02004b78 really takes two arguments (the byte flag is passed in r1).
 */

void func_02037308(ds_ptr arg0) {
    u8 temp_r1;
    temp_r1 = DS_FIELD_R(u8, arg0, 0x14);
    if (temp_r1 != 0) {
        func_02004b78(DS_FIELD_R(ds_ptr, arg0, 4), temp_r1);
    }
    DS_FIELD_W(u8, arg0, 0xC, (u8) (DS_FIELD_R(u8, arg0, 0xC) | 1));
}
