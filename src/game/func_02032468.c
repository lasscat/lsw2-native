/* Converted from lsw2-cpp (func_02032468) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02032468(ds_ptr arg0) {
    ds_ptr temp_ip;
    ds_ptr temp_r0;

    temp_ip                      = DS_FIELD_R(ds_ptr, arg0, 4);
    DS_FIELD_W(s32, temp_ip, 8, (s32) (DS_FIELD_R(s32, temp_ip, 8) | 0x200));
    DS_FIELD_W(u8, arg0, 0xC, (u8) (DS_FIELD_R(u8, arg0, 0xC) | 1));
    temp_r0                      = DS_FIELD_R(ds_ptr, arg0, 4);
    func_02004b68(temp_r0, 1, temp_r0, 2);
}
