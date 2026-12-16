/* Converted from lsw2-cpp (func_02056744) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02056744(s32 arg0, ds_ptr arg1) {
    u8 var_r1;
    ds_ptr temp_ip;
    ds_ptr temp_r0;

    temp_r0 = (ds_ptr) func_02067080(arg0, DS_FIELD_R(u8, arg1, 0x0u), DS_FIELD_R(u8, arg1, 0x1u));
    if (temp_r0 == 0u) {
        return;
    }
    if (DS_FIELD_R(u16, temp_r0, 0xCu) != 2u) { /* ldrh [r4,#0xc] == 2 */
        return;
    }
    var_r1 = 0;
loop_5:
    temp_ip = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c) + (u32) var_r1 * 4u, 0x4Cu);
    if ((temp_ip != 0u) && (DS_FIELD_R(u8, temp_ip, 0x6BBu) == DS_FIELD_R(u8, temp_r0, 0x6BBu))) {
        DS_FIELD_W(s32, temp_r0, 0x8u, DS_FIELD_R(s32, temp_r0, 0x8u) | 2);
        return;
    }
    if (temp_ip == 0u) {
        ds_ptr mark   = ds_stack_mark();
        ds_ptr sp4_va = ds_stack_alloc((u32) (3 * sizeof(s32)));
        s32 *sp4      = DS_PTR(s32, sp4_va);
        sp4[0] = DS_FIELD_R(s32, temp_r0, 0xB0u);
        sp4[1] = DS_FIELD_R(s32, temp_r0, 0xB4u);
        sp4[2] = DS_FIELD_R(s32, temp_r0, 0xB8u);
        game_party_spawn_slot_actor(DS_ADDR(data_0210930c), (s32) var_r1,
                      (s32) DS_FIELD_R(u8, temp_r0, 0x6BBu),
                      (s32) sp4_va, 0u);
        DS_FIELD_W(s32, temp_r0, 0x8u, DS_FIELD_R(s32, temp_r0, 0x8u) | 2);
        game_party_spawn_slot_effect(DS_ADDR(data_0210930c), sp4_va);
        ds_stack_restore(mark);
        return;
    }
    var_r1 += 1;
    if ((u32) var_r1 >= 4u) { /* and r1,#0xff; cmp r1,#4 */
        return;
    }
    goto loop_5;
}
