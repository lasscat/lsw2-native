/* Converted from lsw2-cpp (func_0206aad4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0206aad4(ds_ptr arg0) {
    s32 temp_r0;

    temp_r0 = DS_FIELD_R(s32, arg0, 0x18);
    if (temp_r0 == 0) {
        if (DS_FIELD_R(u8, arg0, 0x81) == 0) {
            DS_FIELD_W(u8, arg0, 0x81, 1U);
            func_02063ae0(1, 0);
        } else if (func_02063948(1, 0) == 3) {
            if (DS_FIELD_R(u8, arg0, 0x81) != 1) {
                DS_FIELD_W(u8, arg0, 0x81, 0U);
            } else {
                DS_FIELD_W(u8, arg0, 0x81, 2U);
                func_02063a90(1, 0);
            }
            return 1;
        }
    } else {
        DS_FIELD_W(s32, arg0, 0x18, (s32) (temp_r0 - 1));
    }
    return 0;
}
