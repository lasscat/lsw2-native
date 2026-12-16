/* Converted from lsw2-cpp (func_02050cf0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02050cf0(ds_ptr arg0) {
    ds_ptr mark;
    ds_ptr sp4_va;
    s32 *sp4;
    ds_ptr dst;
    ds_ptr p;
    ds_ptr st;
    u32 idx_byte;
    u32 off;

    if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
        if (DS_FIELD_R(u8, arg0, 8) < func_02073034()) {
            idx_byte = (u32) DS_FIELD_R(u8, arg0, 8);
            off = idx_byte * 64;
            st = DS_ADDR(data_02106ff3);
            if (DS_FIELD_R(u8, st, off) == 0) {
                DS_FIELD_W(u16, DS_ADDR(data_02106fd8), off, DS_FIELD_R(u8, arg0, 9));
                dst = DS_ADDR(data_02106fb4) + off;
                if (dst != DS_ADDR(data_02106fb4)) {
                    DS_FIELD_W(u32, dst, 0, DS_FIELD_R(u32, DS_ADDR(data_02106fb4), 0));
                    DS_FIELD_W(u32, dst, 4, DS_FIELD_R(u32, DS_ADDR(data_02106d90), 0x228));
                    DS_FIELD_W(u32, dst, 8, DS_FIELD_R(u32, DS_ADDR(data_02106d90), 0x22c));
                }
                DS_FIELD_W(u32, DS_ADDR(data_02106fb8), off,
                           DS_FIELD_R(u32, DS_ADDR(data_02106fb8), off) + 0xF000);
                DS_FIELD_W(u8, DS_ADDR(data_02106ff2), off, 4);
                DS_FIELD_W(u32, DS_ADDR(data_02106fcc), off, (u32) -1);
            }
            DS_FIELD_W(u8, st, off, 0);
            game_state_push_slot(0);
            p = DS_ADDR(data_02106fb4) + off;

            /* func_02091b88 receives the address of sp4 as a 32-bit s32 arg,
             * so keep the buffer in the DS scratch arena. */
            mark  = ds_stack_mark();
            sp4_va = ds_stack_alloc(0xC);
            sp4 = DS_PTR(s32, sp4_va);
            sp4[0] = DS_FIELD_R(u32, p, 0);
            sp4[1] = DS_FIELD_R(u32, p, 4);
            sp4[2] = DS_FIELD_R(u32, p, 8);
            game_party_spawn_slot_actor(DS_ADDR(data_0210930c), DS_FIELD_R(u8, arg0, 8),
                          DS_FIELD_R(s16, DS_ADDR(data_02106fd8), off),
                          (s32) sp4_va, 1);
            game_state_pop_slot();
            ds_stack_restore(mark);
        }
    }
    return 0;
}
