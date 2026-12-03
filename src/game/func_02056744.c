/* Converted from lsw2-cpp (func_02056744) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02056744(s32 arg0, ds_ptr arg1) {
    s32 sp4[3];
    u8 var_r1;
    void *temp_ip;
    void *temp_r0;

    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    if (temp_r0 == NULL) {
        return;
    }
    if (DS_FIELD_R(u16, temp_r0, 0xC) != 2) {
        return;
    }
    var_r1 = 0;
loop_5:
    temp_ip = DS_FIELD_R(ds_ptr, ((s32 *) (DS_ADDR(data_0210930c) + (var_r1 * 4))), 0x4C);
    if ((temp_ip != NULL) && (DS_FIELD_R(u8, temp_ip, 0x6BB) == DS_FIELD_R(u8, temp_r0, 0x6BB))) {
        DS_FIELD_W(s32, temp_r0, 8, (s32) (DS_FIELD_R(s32, temp_r0, 8) | 2));
        return;
    }
    if (temp_ip == NULL) {
        sp4[0] = DS_FIELD_R(s32, temp_r0, 0xB0);
        sp4[1] = DS_FIELD_R(s32, temp_r0, 0xB4);
        sp4[2] = DS_FIELD_R(s32, temp_r0, 0xB8);
        func_02091b88(DS_ADDR(data_0210930c), var_r1, DS_FIELD_R(u8, temp_r0, 0x6BB), sp4, 0);
        DS_FIELD_W(s32, temp_r0, 8, (s32) (DS_FIELD_R(s32, temp_r0, 8) | 2));
        func_02091a78(DS_ADDR(data_0210930c), sp4);
        return;
    }
    var_r1 += 1;
    if ((u32) var_r1 >= 4U) {
        return;
    }
    goto loop_5;
}
