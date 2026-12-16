/* Converted from lsw2-cpp (func_020565d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020565d4(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    s8 var_ip;
    s8 var_r1;
    ds_ptr temp;

    var_r1 = -1;
    var_ip = 0;
loop_1:
    temp = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c) + ((u32)var_ip << 2), 0x4C);
    if (temp == 0) {
        goto end_1;
    }
    if (*arg1 == DS_FIELD_R(u8, temp, 0x6BB)) {
        var_r1 = var_ip;
    }
    var_ip += 1;
    if ((s32) var_ip < 4) {
        goto loop_1;
    }
end_1:
    var_ip -= 1;
    if (var_r1 == -1) {
        return;
    }
    if (var_ip != var_r1) {
        game_party_swap_slots(DS_ADDR(data_0210930c), var_r1, var_ip);
    }
    game_party_clear_slot(DS_ADDR(data_0210930c), var_ip);
}
