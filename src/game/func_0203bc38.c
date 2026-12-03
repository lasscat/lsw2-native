/* Converted from lsw2-cpp (func_0203bc38) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0203bc38 (104 bytes).
 * Names and types are inferred from the binary.
 */

s32 func_0203bc38(ds_ptr arg0) {
    s16 temp_r1_4;
    s32 temp_r1;
    void *temp_r1_2;
    void *temp_r1_3;

    temp_r1 = DS_FIELD_R(s32, arg0, 0x54);
    if (temp_r1 != 0) {
        func_02018200(DS_FIELD_R(ds_ptr, arg0, 4), temp_r1, 0);
    }
    temp_r1_2 = DS_FIELD_R(ds_ptr, arg0, 4);
    temp_r1_3 = temp_r1_2 + 0x60;
    if (temp_r1_3 != (arg0 + 0x40)) {
        DS_FIELD_W(s32, temp_r1_3, 0, (s32) DS_FIELD_R(s32, arg0, 0x40));
        DS_FIELD_W(s32, temp_r1_3, 4, (s32) DS_FIELD_R(s32, arg0, 0x44));
        DS_FIELD_W(s32, temp_r1_3, 8, (s32) DS_FIELD_R(s32, arg0, 0x48));
    }
    temp_r1_4                    = DS_FIELD_R(s16, arg0, 0x32);
    DS_FIELD_W(s16, arg0, 0x32, (s16) (temp_r1_4 - 1));
    if ((s32) temp_r1_4 <= 0) {
        return 1;
    }
    return 0;
}
