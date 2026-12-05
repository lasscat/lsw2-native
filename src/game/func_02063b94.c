/* Converted from lsw2-cpp (func_02063b94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02063b94(ds_ptr arg0) {
    s32 sp[3];
    ds_ptr temp_r2;
    ds_ptr var_r5;
    ds_ptr mark;
    ds_ptr buf;

    temp_r2 = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358),
                         (u32)DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A) * 4u);
    if (temp_r2 == 0u) {
        return;
    }
    sp[0]                                = DS_FIELD_R(s32, temp_r2, 0xB0);
    sp[1]                                = DS_FIELD_R(s32, temp_r2, 0xB4);
    sp[2]                                = DS_FIELD_R(s32, temp_r2, 0xB8);
    DS_FIELD_W(u8, arg0, 0x60, (u8) (DS_FIELD_R(u8, arg0, 0x60) + 1));
    var_r5                               = DS_FIELD_R(ds_ptr, arg0, 4);
    if (var_r5 == 0u) {
        return;
    }

    /* ARM passes sp+0/+4/+8 as a DS address to func_02063df8. */
    mark = ds_stack_mark();
    buf  = ds_stack_alloc(0xc);
    DS_FIELD_W(s32, buf, 0, sp[0]);
    DS_FIELD_W(s32, buf, 4, sp[1]);
    DS_FIELD_W(s32, buf, 8, sp[2]);
    do {
        func_02063df8(DS_FIELD_R(ds_ptr, var_r5, 0), buf);
        var_r5 = DS_FIELD_R(ds_ptr, var_r5, 4);
    } while (var_r5 != 0u);
    ds_stack_restore(mark);
}
