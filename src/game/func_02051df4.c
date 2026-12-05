/* Converted from lsw2-cpp (func_02051df4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02051df4(ds_ptr arg0, s32 arg1, s32 arg2) {
    ds_vec3 a;
    ds_vec3 b;
    ds_ptr temp;
    s32 u;
    ds_ptr mark = ds_stack_mark();
    ds_ptr v_addr = ds_stack_alloc(sizeof(ds_vec3));

    a.x                         = DS_FIELD_R(s16, arg0, 0) << 0xC;
    a.y                         = DS_FIELD_R(s16, arg0, 2) << 0xC;
    a.z                         = DS_FIELD_R(s16, arg0, 4) << 0xC;
    u                           = DS_FIELD_R(u16, arg0, 8) << 0xC;
    b.x                         = u;
    b.y                         = u;
    b.z                         = u;
    temp                        = func_02096828(DS_ADDR(data_0210930c), a, b, 3, (u8)arg1, (u8)arg2);
    DS_FIELD_W(u8, temp, 0x2C, 1);
    DS_FIELD_W(u8, temp, 0x2D, DS_FIELD_R(u8, arg0, 0x12));
    DS_FIELD_W(u8, temp, 0x1E, DS_FIELD_R(u8, arg0, 0x10));
    DS_FIELD_W(u8, temp, 0x1F, DS_FIELD_R(u8, arg0, 0x11));
    DS_FIELD_W(s32, v_addr, 0, DS_FIELD_R(s16, arg0, 0xA) << 0xC);
    DS_FIELD_W(s32, v_addr, 4, DS_FIELD_R(s16, arg0, 0xC) << 0xC);
    DS_FIELD_W(s32, v_addr, 8, DS_FIELD_R(s16, arg0, 0xE) << 0xC);
    if (temp + 0x30 != v_addr) {
        DS_FIELD_W(s32, temp, 0x30, DS_FIELD_R(s32, v_addr, 0));
        DS_FIELD_W(s32, temp, 0x34, DS_FIELD_R(s32, v_addr, 4));
        DS_FIELD_W(s32, temp, 0x38, DS_FIELD_R(s32, v_addr, 8));
    }
    ds_stack_restore(mark);
    return 0;
}
