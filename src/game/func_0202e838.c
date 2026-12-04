/* Converted from lsw2-cpp (func_0202e838) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202e838(s32 arg0) {
    ds_ptr sp_mark  = ds_stack_mark();
    ds_ptr sp1C_va  = ds_stack_alloc(12u);
    ds_ptr first_va = ds_stack_alloc(4u);
    ds_ptr temp_r0;

    func_02018278(sp1C_va, (ds_ptr) (u32) arg0, func_0202cb44((ds_ptr) ((u32) arg0 + 0x5E0u)),
                  0x14, 0x28, 0xF, 0x28);
    func_0202db74(first_va, (ds_ptr) (u32) arg0);
    temp_r0 = func_0205e80c(0x40u, 1u, 4);
    if (temp_r0 != 0u) {
        func_02032b44(temp_r0, arg0, sp1C_va, DS_FIELD_R(s32, first_va, 0u), 1u, 0, 6, 0, -0x1000);
    }
    ds_stack_restore(sp_mark);
    return temp_r0;
}
