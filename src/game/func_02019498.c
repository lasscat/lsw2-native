/* Converted from lsw2-cpp (func_02019498) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02019498(ds_ptr arg0, ds_ptr arg1) {
    u16 temp_r0;
    u8 temp_r0_2;
    void *temp_r4;

    if (DS_FIELD_R(u8, arg0, 0x1C1) != 0) {
        return;
    }
    temp_r4 = *arg1;
    if (temp_r4 == NULL) {
        return;
    }
    temp_r0 = DS_FIELD_R(u16, temp_r4, 0xC);
    if ((temp_r0 != 1) && (temp_r0 != 2)) {
        return;
    }
    if ((temp_r0 == 2) && (DS_FIELD_R(u8, temp_r4, 0x6BB) != 0xB)) {
        return;
    }
    if (DS_FIELD_R(s32, arg0, 0x1BC) == DS_FIELD_R(u8, temp_r4, 0x5DA)) {
        return;
    }
    temp_r0_2 = *((u8 *) (DS_ADDR(data_020f6bab) + (DS_FIELD_R(u8, temp_r4, 0x6C3) * 0x24)));
    if ((temp_r0_2 != 0) && (temp_r0_2 != 2)) {
        return;
    }
    if (temp_r0_2 == 0) {
        if (func_0202ca70(temp_r4 + 0x5E0, 7, arg0, 2) != 0) {
            return;
        }
        func_020190b4(arg0, temp_r4, 0x28);
        return;
    }
    func_02019554(arg0);
}
