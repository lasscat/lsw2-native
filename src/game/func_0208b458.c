/* Converted from lsw2-cpp (func_0208b458) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208b458(ds_ptr arg0, s32 arg1) {
    ds_ptr mark;
    ds_ptr sp0;
    s32 temp_r4;
    ds_ptr temp_r1;
    ds_ptr temp_r2;

    if (arg1 >= 0x15) {
        return;
    }
    mark = ds_stack_mark();
    sp0  = ds_stack_alloc(0x10);

    temp_r2 = DS_FIELD_R(ds_ptr, arg0, 0x64);
    DS_FIELD_W(s32, temp_r2, 8, (s32) (DS_FIELD_R(s32, temp_r2, 8) | 1));
    temp_r4 = func_02053b14((ds_ptr)((u32)arg0 + 8));
    ds_sprintf(sp0, DS_ADDR(data_020ff458), func_0208c72c(DS_ADDR(data_02104dc4), arg1));
    func_0208adb8(arg0, (ds_ptr)((u32)temp_r4 + 0x40A), sp0);
    if (func_0208c77c(DS_ADDR(data_02104dc4), arg1) == 0) {
        ds_stack_restore(mark);
        return;
    }
    temp_r1 = DS_FIELD_R(ds_ptr, arg0, 0x68);
    DS_FIELD_W(s32, temp_r1, 8, (s32) (DS_FIELD_R(s32, temp_r1, 8) | 1));
    ds_stack_restore(mark);
}
