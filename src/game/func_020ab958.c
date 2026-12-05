/* Converted from lsw2-cpp (func_020ab958) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ab958(ds_ptr arg0) {
    ds_ptr ip;
    ds_ptr temp_r3;
    ds_ptr temp_r4;
    ds_ptr addr_r1;
    s32 val_r1;

    ip = DS_FIELD_R(ds_ptr, arg0, 4);
    temp_r3 = (ds_ptr) ((u32) ip + (u32) DS_FIELD_R(u16, ip, 0xe));
    temp_r4 = (ds_ptr) ((u32) ip + (u32) DS_FIELD_R(s32, temp_r3, 0xc));
    temp_r4 = (ds_ptr) ((u32) temp_r4 + (u32) DS_FIELD_R(s32, temp_r4, 8));
    addr_r1 = (ds_ptr) ((u32) temp_r4 + (u32) DS_FIELD_R(u16, temp_r4, 0xa));
    addr_r1 = (ds_ptr) ((u32) temp_r4 + (u32) DS_FIELD_R(s32, addr_r1, 8));
    val_r1 = DS_FIELD_R(s32, addr_r1, 0x14);
    /* ARM lsl r1,#0x10 / lsr r1,#0x10 and cmp r1,r3,lsr #0x10 -> u16 trunc */
    if ((u16) val_r1 != (u16) DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 0xc), 8)) {
        func_020ab9cc(arg0, temp_r4, DS_FIELD_R(ds_ptr, arg0, 0xc));
        func_020abad0(arg0, temp_r4, DS_FIELD_R(ds_ptr, arg0, 0xc));
    }
    return 1;
}
