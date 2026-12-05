/* Converted from lsw2-cpp (func_02056490) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02056490(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    ds_ptr mark = ds_stack_mark();
    ds_ptr sp0 = ds_stack_alloc(0x1cu);
    ds_ptr temp_r0;

    if (!(DS_GLOBAL(s32, data_027e02a8) & 0x40)) {
        ds_ptr entry = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358),
                                  (u32)DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A) * 4u);
        temp_r0 = DS_FIELD_R(ds_ptr, entry, 0x5F8);
        if (temp_r0 == 0u) {
            ds_stack_restore(mark);
            return;
        }
        if (DS_FIELD_R(u8, temp_r0, 0xE) != 1) {
            ds_stack_restore(mark);
            return;
        }
        func_02048a54(temp_r0, *arg1);
        ds_stack_restore(mark);
        return;
    }
    DS_FIELD_W(u8, sp0, 0x0, DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A));
    DS_FIELD_W(u8, sp0, 0x1, *arg1);
    func_020b04f0(DS_ADDR(data_0210794c), 0x25, sp0, 0xFF);
    ds_stack_restore(mark);
}
