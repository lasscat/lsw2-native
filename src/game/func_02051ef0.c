/* Converted from lsw2-cpp (func_02051ef0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02051ef0(ds_ptr arg0, s32 arg1, s32 arg2) {
    ds_vec3 a;
    ds_vec3 b;
    ds_ptr temp;
    s32 u;
    s32 w;
    ds_ptr v_va;
    ds_ptr mark;

    a.x                         = DS_FIELD_R(s16, arg0, 0) << 0xC;
    a.y                         = DS_FIELD_R(s16, arg0, 2) << 0xC;
    a.z                         = DS_FIELD_R(s16, arg0, 4) << 0xC;
    u                           = DS_FIELD_R(u16, arg0, 8) << 0xC;
    w                           = DS_FIELD_R(u16, arg0, 0xA) << 0xC;
    b.x                         = u;
    b.y                         = w;
    b.z                         = u;
    temp                        = func_02096828(DS_ADDR(data_0210930c), a, b, 3, arg1, arg2);
    DS_FIELD_W(u8, temp, 0x2C, 2);
    DS_FIELD_W(u8, temp, 0x2D, DS_FIELD_R(u8, arg0, 0x14));
    DS_FIELD_W(u8, temp, 0x1E, DS_FIELD_R(u8, arg0, 0x12));
    DS_FIELD_W(u8, temp, 0x1F, DS_FIELD_R(u8, arg0, 0x13));
    mark                        = ds_stack_mark();
    v_va                        = ds_stack_alloc(12);
    DS_FIELD_W(s32, v_va, 0, DS_FIELD_R(s16, arg0, 0xC) << 0xC);
    DS_FIELD_W(s32, v_va, 8, DS_FIELD_R(s16, arg0, 0x10) << 0xC);
    DS_FIELD_W(s32, v_va, 4, DS_FIELD_R(s16, arg0, 0xE) << 0xC);
    if (temp + 0x30 != v_va) {
        DS_FIELD_W(s32, temp, 0x30, DS_FIELD_R(s32, v_va, 0));
        DS_FIELD_W(s32, temp, 0x34, DS_FIELD_R(s32, v_va, 4));
        DS_FIELD_W(s32, temp, 0x38, DS_FIELD_R(s32, v_va, 8));
    }
    ds_stack_restore(mark);
    return 0;
}
