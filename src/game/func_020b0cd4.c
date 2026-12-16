/* Converted from lsw2-cpp (func_020b0cd4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interfaces: unknown virtuals retain their observed vtable slots.
 * Declarations only: the original vtables remain in the ROM data. */
/* Lowered decl-only C++ vtable class ObjectB0CD4 to DS_VCALL */

/* Lowered decl-only C++ vtable class ObjectB348 to DS_VCALL */

void func_020b0cd4(ds_ptr self) {
    u32 world;
    u16 id;
    s32 i;
    u32 count;
    u8 c;

    if (DS_FIELD_R(u8, self, 6u) != 0) {
        if (DS_FIELD_R(s8, self, 12u) > 0) {
            DS_FIELD_W(s8, self, 12u, (s8)(DS_FIELD_R(s8, self, 12u) - 1));
            if (DS_FIELD_R(s8, self, 12u) == 0) {
                func_020b10f4(self);
            }
        }
    }
    world = DS_FIELD_R(u32, DS_ADDR(data_0210930c), 0x4Cu);
    if (DS_FIELD_R(u8, self, 7u) == 0) {
        return;
    }
    if (DS_FIELD_R(u32, DS_ADDR(data_02102900), 0x48u) != 0 || DS_FIELD_R(u32, DS_ADDR(data_02102900), 0x68u) != 0) {
        return;
    }
    {
        ds_ptr mgr_va = DS_GLOBAL(ds_ptr, data_021092f4);
        id = DS_FIELD_R(u16, DS_VCALL(mgr_va, 0x00u, ds_ptr (*)(ds_ptr, s32), mgr_va, 0), 0x66u);
    }
    if (id == DS_FIELD_R(u16, DS_ADDR(data_02104d2c), 2u)) {
        u32 p;
        if (DS_FIELD_R(u32, self, 0x10u) == 0) {
            return;
        }
        p = DS_FIELD_R(u32, DS_ADDR(data_02102900), 4u);
        if ((p != 0u ? DS_FIELD_R(u32, p, 4u) : 0u) != 0x23u) {
            u32 q;
            if (DS_FIELD_R(u32, DS_ADDR(data_02102900), 0x48u) == 0 && DS_FIELD_R(u32, DS_ADDR(data_02102900), 0x68u) == 0) {
                q = DS_FIELD_R(u32, DS_ADDR(data_02102900), 0u);
                if ((q != 0u ? DS_FIELD_R(u32, q, 4u) : 0u) == 4u) {
                    if ((DS_GLOBAL(s32, data_027e02a8) & 0x40) == 0 && DS_FIELD_R(u8, self, 8u) == 0 && DS_FIELD_R(u8, self, 13u) == 0) {
                        if (func_02060198(DS_ADDR(data_02102900)) == 0 && DS_FIELD_R(u8, world, 0x5d6u) == 0) {
                            ds_ptr obj_b348 = DS_GLOBAL(ds_ptr, data_0210b348);
                            game_state_request_transition(DS_ADDR(data_02102900), 0x23, 1, 0, 0, 0);
                            DS_VCALL(obj_b348, 0x4Cu, void (*)(ds_ptr, s32), obj_b348, 0);
                        }
                    }
                }
            }
        }
        if (DS_FIELD_R(u8, self, 13u) == 1) {
            if (DS_FIELD_R(u8, self, 8u) == 0 && DS_FIELD_R(u8, DS_ADDR(data_02104d2c), 6u) > 1) {
                ds_ptr sp_mark = ds_stack_mark();
                ds_ptr bufB_va = ds_stack_alloc(0x1cu);
                ds_ptr obj_92f4 = DS_GLOBAL(ds_ptr, data_021092f4);
                func_02087088(DS_ADDR(data_02104d90));
                DS_FIELD_W(u16, bufB_va, 4u, (u16)func_02062ae4(5000));
                DS_FIELD_W(u8, bufB_va, 6u, 0u);
                func_020b04f0(DS_ADDR(data_0210794c), 10u, bufB_va, 255u);
                ds_stack_restore(sp_mark);
                DS_VCALL(obj_92f4, 0x18u, void (*)(ds_ptr, s32), obj_92f4, 0);
                DS_FIELD_W(u8, self, 8u, 1u);
            }
            DS_FIELD_W(u8, self, 13u, 0u);
            return;
        }
        if (DS_FIELD_R(u8, self, 13u) == 2) {
            func_020b111c(self, 0);
            func_020b10a8(self);
            DS_FIELD_W(u32, self, 0x10u, 0u);
            DS_FIELD_W(u8, self, 13u, 0u);
            func_02093c9c(DS_ADDR(data_0210930c), 0);
            return;
        }
        return;
    } else {
        if (DS_FIELD_R(u32, self, 0x10u) == 0) {
            for (i = 0; i < 16; i++) {
                if (func_020b0c60(id, i) != 0) {
                    if (func_020b0c60(DS_FIELD_R(u16, DS_ADDR(data_02104d2c), 2u), i) == 0) {
                        DS_FIELD_W(u32, self, 0x10u, (u32)i);
                        break;
                    }
                }
            }
        } else {
            if (DS_FIELD_R(u32, DS_ADDR(data_0210930c), 0x68u) != 0) {
                func_02088b84(DS_ADDR(data_02104df4), (u8)game_world_get_level_id(DS_ADDR(data_0210930c)));
                game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 14, (s32)game_world_get_level_id(DS_ADDR(data_0210930c)), 0);
                game_state_request_transition(DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
            }
            func_020b111c(self, 0);
            func_020b10a8(self);
            DS_FIELD_W(u32, self, 0x10u, 0u);
            DS_FIELD_W(u8, self, 13u, 0u);
            return;
        }
    }
    DS_FIELD_W(u16, DS_ADDR(data_02104d2c), 2u, id);
    count = 0u;
    for (i = 0; i < func_02073044(); i++) {
        if (id & (1u << (u32)i)) {
            count = (count + 1u) & 0xffu;
        }
    }
    DS_FIELD_W(u8, DS_ADDR(data_02104d2c), 6u, (u8)count);
    c = (u8)(count & 0xffu);
    if (c > 1 && DS_FIELD_R(u8, self, 14u) != c) {
        ds_ptr sp_mark = ds_stack_mark();
        ds_ptr bufA_va = ds_stack_alloc(0x1cu);
        game_input_set_player_count(DS_ADDR(data_021027f8), (s32)(count & 0xffu));
        func_02073054(DS_FIELD_R(u8, DS_ADDR(data_02104d2c), 6u));
        DS_FIELD_W(u8, bufA_va, 1u, (u8)func_02073044());
        DS_FIELD_W(u8, bufA_va, 0u, DS_FIELD_R(u8, DS_ADDR(data_02104d2c), 6u));
        func_020b04f0(DS_ADDR(data_0210794c), 19u, bufA_va, 255u);
        ds_stack_restore(sp_mark);
    }
    DS_FIELD_W(u8, self, 14u, DS_FIELD_R(u8, DS_ADDR(data_02104d2c), 6u));
}
