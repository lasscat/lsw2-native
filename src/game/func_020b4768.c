/* Converted from lsw2-cpp (func_020b4768) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b4768(s32 arg0, s8 arg1, s8 arg2, s8 arg3) {
    ds_ptr temp_ip;
    ds_ptr cur;

    temp_ip = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210dafc), (u32)arg0 << 2);
    if (temp_ip == 0u) {
        return;
    }
    DS_GLOBAL(ds_ptr, data_0210daf0) = temp_ip;
    if (arg3 != 0) {
        if ((u8)arg1 != 0xFFu) {
            DS_FIELD_W(u8, temp_ip, 0x36u, (u8)arg1);
        }
        cur = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210daf0), 0x0u);
        DS_FIELD_W(u8, cur, 0x37u, (u8)arg2);
        cur = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210daf0), 0x0u);
        DS_FIELD_W(u8, cur, 0x38u, (u8)arg3);
    } else {
        DS_FIELD_W(u8, temp_ip, 0x36u, (u8)arg2);
    }
    DS_GLOBAL(ds_ptr, data_0210daf0) = 0u;
}
