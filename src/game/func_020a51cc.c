/* Converted from lsw2-cpp (func_020a51cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020a51cc(ds_ptr arg0) {
    u8 temp_r2;
    u8 temp_r2_2;
    u8 temp_r3;

    temp_r3 = DS_FIELD_R(u8, arg0, 0x2E8);
    if (temp_r3 != 0) {
        temp_r2_2 = DS_FIELD_R(u8, arg0, 0x2E2);
        if ((u32) temp_r2_2 < (u32) DS_FIELD_R(u8, arg0, 0x2E1)) {
            return func_02067b48(DS_FIELD_R(s32, arg0, 0x21C), (u8) (temp_r2_2 + 1));
        }
    }
    if (temp_r3 == 0) {
        temp_r2 = DS_FIELD_R(u8, arg0, 0x2E2);
        if ((u32) temp_r2 > (u32) DS_FIELD_R(u8, arg0, 0x2E1)) {
            return func_02067b48(DS_FIELD_R(s32, arg0, 0x21C), (u8) (temp_r2 - 1));
        }
    }
    return 0;
}
