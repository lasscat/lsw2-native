/* Converted from lsw2-cpp (func_0202e6f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202e6f8(s32 arg0) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr sp1C_va = ds_stack_alloc(12u);
    ds_ptr temp_r0;

    func_02018278(sp1C_va, (ds_ptr) (u32) arg0, func_0202cb44((ds_ptr) ((u32) arg0 + 0x5E0u)),
                  0x82, 0xB4, 0x14, 0x32);
    temp_r0 = func_0205e80c(0x40u, 1u, 4);
    if (temp_r0 != 0u) {
        func_02032b44(temp_r0, arg0, sp1C_va, 0x2000, 1u, 0, 1, 0, -0x1000);
    }
    ds_stack_restore(sp_mark);
    return temp_r0;
}
