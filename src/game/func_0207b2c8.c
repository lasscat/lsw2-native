/* Converted from lsw2-cpp (func_0207b2c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207b2c8(s32 arg0, ds_ptr arg1, s8 arg2) {
    if (arg2 == DS_FIELD_R(u8, arg1, 0x6C3)) {
        return;
    }
    if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
        ds_ptr mark   = ds_stack_mark();
        ds_ptr buf_va = ds_stack_alloc(0x1Cu);
        u8 *buf       = DS_PTR(u8, buf_va);
        buf[0] = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A);
        buf[1] = arg2;
        func_020b04f0(DS_ADDR(data_0210794c), 0x2F, buf_va, 0xFF);
        ds_stack_restore(mark);
        return;
    }
    func_0207b3bc(arg1, arg2);
}
