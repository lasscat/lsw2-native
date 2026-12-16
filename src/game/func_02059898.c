/* Converted from lsw2-cpp (func_02059898) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02059898(s32 arg0, ds_ptr arg1) {
    s32 temp_r0;
    s32 var_r1;
    ds_ptr base = DS_ADDR(data_02102900);

    /* ARM: mov r2,r1; ldrb r1,[r2,#0]; ldrb r2,[r2,#1]; bl func_02067080
     * with r0 = arg0; cmp r0,#0 and return early when zero. */
    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0x0),
                            DS_FIELD_R(u8, arg1, 0x1));
    if (temp_r0 == 0) {
        return;
    }

    /* ARM: ldr r1,[data_02102900+0]; cmp r1,#0; ldrne r1,[r1+4]; moveq r1,#0. */
    ds_ptr p = DS_FIELD_R(ds_ptr, base, 0x0);
    if (p != 0) {
        var_r1 = DS_FIELD_R(s32, p, 0x4);
    } else {
        var_r1 = 0;
    }
    if (var_r1 != 4) {
        return;
    }
    /* The result of func_02067080 is homed at [sp,#0] and passed as arg 5. */
    game_state_queue_slot_message(base, 0, 0x14, 1, temp_r0);
}
