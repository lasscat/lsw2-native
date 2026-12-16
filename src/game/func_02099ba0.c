/* Converted from lsw2-cpp (func_02099ba0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Self layout: f2b04 (+0x2b04) f2b06 (+0x2b06) team[4] (+0x2b10) flag[4] (+0x2b14). */
/* Player inside Game at data_02104d90: base +0x2240, stride 0x40, f08 at +8, f23 at +0x23. */

/* arg1 is the payload kind (only 3 and 9 do anything); arg2 holds the payload bytes. */
void func_02099ba0(ds_ptr arg0_va, s32 arg1, ds_ptr arg2) {
    game_state_push_slot(1);
    /* ARM tests kind 9 first (0x1c..0x38) then kind 3 (0x80), so the two
     * branches are kept in that exact textual/evaluation order. */
    if (arg1 == 9) {
        u8 slot = DS_FIELD_R(u8, arg2, 0);
        s8 value = (s8) DS_FIELD_R(u8, arg2, 1);
        DS_FIELD_W(s8, arg0_va, 0x2b10u + (u32) slot, value);
        DS_FIELD_W(u8, arg0_va, 0x2b14u + (u32) slot, 1);
        func_02099914(arg0_va);
        DS_FIELD_W(u8, arg0_va, 0x2b06u,
                   (u8) (DS_FIELD_R(u8, arg0_va, 0x2b06u) + 1));
    } else if (arg1 == 3) {
        u32 v = DS_FIELD_R(u32, arg2, 0);
        u32 obj = DS_GLOBAL(ds_ptr, data_021092f4);
        DS_GLOBAL(u32, data_02107654) = v;
        DS_GLOBAL(u32, data_02101ad4) = v;
        if (DS_VCALL(obj, 0x1cu, s32 (*)(ds_ptr), obj) != 0) {
            /* refresh() inlined: ARM 0xcc..0x110 (then store u16 at 0x2b04). */
            u8 i = 0;
            if (func_02073034() > 0) {
                do {
                    s8 team = DS_FIELD_R(s8, arg0_va, 0x2b10u + (u32) i);
                    /* ARM ldr r3,[r7,r0,lsl #2]: word index at team * 4. */
                    u32 value = DS_FIELD_R(u32, DS_ADDR(data_020ffa00), (u32) (s32) team * 4u);
                    u32 game_va = DS_ADDR(data_02104d90) + (u32) i * 0x40u;
                    DS_FIELD_W(u16, game_va, 0x2248u, (u16) value);
                    DS_FIELD_W(u8, game_va, 0x2263u, 1);
                    i++;
                } while (i < func_02073034());
            }
            {
                ds_ptr p = DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad0u);
                u8 fv = DS_FIELD_R(u8, p, 0x40u);
                game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 0xf, fv, 0);
            }
            game_state_request_transition(DS_ADDR(data_02102900), 0x2a, 1, 0, 0, 0);
            DS_FIELD_W(u16, arg0_va, 0x2b04u, DS_FIELD_R(u16, arg2, 4));
        } else {
            /* refresh() inlined: ARM 0x170..0x1a4 (no u16 store). */
            u8 i = 0;
            if (func_02073034() > 0) {
                do {
                    s8 team = DS_FIELD_R(s8, arg0_va, 0x2b10u + (u32) i);
                    u32 value = DS_FIELD_R(u32, DS_ADDR(data_020ffa00), (u32) (s32) team * 4u);
                    u32 game_va = DS_ADDR(data_02104d90) + (u32) i * 0x40u;
                    DS_FIELD_W(u16, game_va, 0x2248u, (u16) value);
                    DS_FIELD_W(u8, game_va, 0x2263u, 1);
                    i++;
                } while (i < func_02073034());
            }
            {
                ds_ptr p = DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad0u);
                u8 fv = DS_FIELD_R(u8, p, 0x40u);
                game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 0xf, fv, 0);
            }
            game_state_request_transition(DS_ADDR(data_02102900), 0x2a, 1, 0, 0, 0);
        }
    }
    game_state_pop_slot();
}
