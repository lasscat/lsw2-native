/* Converted from lsw2-cpp (func_02081994) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02081994 (124 bytes).
 * Names and types are inferred from the binary.
 */
void func_02081994(ds_ptr arg0, s32 arg1) {
    s32 temp_r4;
    void *temp_r6;

    temp_r4                                     = arg1 * 6;
    temp_r6                                     = (s32 *) (DS_ADDR(data_02104de2) + temp_r4);
    *((s8 *) (DS_ADDR(data_02104de2) + temp_r4)) = func_020832b0(arg0, 0);
    DS_FIELD_W(s8, temp_r6, 1, func_020832b0(arg0, 2));
    DS_FIELD_W(s8, temp_r6, 2, func_020832b0(arg0, 1));
    DS_FIELD_W(s8, temp_r6, 3, func_020832b0(arg0, 3));
    DS_FIELD_W(s8, temp_r6, 4, func_020832b0(arg0, 4));
    DS_FIELD_W(s8, temp_r6, 5, func_02083340(arg0, DS_FIELD_R(s32, arg0, 0x100)));
}
