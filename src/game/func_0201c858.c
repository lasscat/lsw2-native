/* Converted from lsw2-cpp (func_0201c858) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201c858(ds_ptr arg0_va, s32 arg1, u16 arg2) {
    u16 *arg0 = (arg0_va != 0u) ? DS_PTR(u16, arg0_va) : NULL;
    u16 *temp_ip;

    temp_ip = arg0 + arg1;
    if (arg2 == DS_FIELD_R(u16, temp_ip, 2)) {
        return;
    }
    DS_FIELD_W(u16, temp_ip, 2, arg2);
    if (arg2 == 0xFFFF) {
        *arg0 &= ~(1 << arg1);
        return;
    }
    *arg0 |= 1 << arg1;
}
