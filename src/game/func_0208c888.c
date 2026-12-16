/* Converted from lsw2-cpp (func_0208c888) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* DS layout offsets used below (all addresses are 32-bit ds_ptr):
 * Self: type @0x08, f_0c @0x0c, f_10 @0x10, f_14 @0x14, sub @0x2c, f_bc @0xbc.
 * Game: inner ds_ptr @0x04, mode @0x68.  Inner: id @0x04.
 * Globals: slots[4] @0x4c (4 bytes each).  SlotRow: vals[4] @0x04 (2 bytes each).
 * Ent: byte @0x6bb.  Item entries at data_02104d94 are 12 bytes each.
 */

static inline s32 game_inner_id(void) {
    ds_ptr in = DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 0x04);
    return in != 0 ? DS_FIELD_R(s32, in, 0x04) : 0;
}

/* Reached only through the pointer table data_020ff478.  Runs a long setup
 * sequence over several global subsystems, branching on self->type.
 * All structure fields are read with DS_FIELD_R at their exact ARM offsets. */
void func_0208c888(ds_ptr self_va) {
    u32 i;

    func_0207f4c4(DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad8));

    if (func_02093fd0(DS_FIELD_R(s32, self_va, 0x0c)) == 0x10) {
        for (i = 0; i < 4; i++) {
            func_0208562c(DS_ADDR(data_02104d94) + (u32)i * 12u);
        }
        func_0208c628(DS_ADDR(data_02104dc4));
        game_save_set_flag(DS_ADDR(data_02104d90), 10, 0);
    }
    if (DS_FIELD_R(s32, self_va, 0x08) == 5) {
        game_save_reset_state(DS_ADDR(data_02104d90));
    }
    func_0208cfdc();

    if (DS_FIELD_R(s32, DS_ADDR(data_02102900), 0x68) != 0x1e && game_inner_id() != 0x1e) {
        if (func_02093fd0(DS_FIELD_R(s32, self_va, 0x0c)) == 0x10) {
            func_020ac278(DS_ADDR(data_027e0874), 6, 0xfa00);
        } else {
            func_020ac278(DS_ADDR(data_027e0874), 1, 0x1d4c0);
        }
    }

    func_02068148(DS_ADDR(data_027e0864));
    func_020b3ab0(DS_ADDR(data_027e0bd0));
    func_02068268(DS_ADDR(data_027e0864), func_02093f80(DS_FIELD_R(s32, self_va, 0x0c)));
    func_02053f44(DS_ADDR(data_02101b78), 0x100);
    func_02085e74(DS_ADDR(data_02104d90), DS_FIELD_R(s32, self_va, 0x0c),
                  DS_FIELD_R(s32, self_va, 0x14), DS_FIELD_R(s32, self_va, 0x10));
    DS_GLOBAL(s32, data_02101b70) = 0x1000;

    if (DS_FIELD_R(s32, self_va, 0x08) == 0xe || DS_FIELD_R(s32, self_va, 0x08) == 0x12) {
        func_02089a6c(DS_ADDR(data_02104df4));
    } else if (DS_FIELD_R(s32, self_va, 0x08) == 4) {
        func_02089a78(DS_ADDR(data_02104df4));
    }
    func_02090ae8(DS_ADDR(data_0210930c), DS_FIELD_R(s32, self_va, 0x0c),
                  DS_FIELD_R(s32, self_va, 0x14));
    if (DS_FIELD_R(s32, self_va, 0x08) == 0x10) {
        func_02089ba8(DS_ADDR(data_02104df4));
    } else {
        func_02091310(DS_ADDR(data_0210930c), DS_FIELD_R(s32, self_va, 0x10));
        DS_GLOBAL(u32, data_02104d90) &= ~1u;
    }
    if (func_02093fa8(game_world_get_level_id(DS_ADDR(data_0210930c))) == 1) {
        func_020b9c4c(DS_ADDR(data_0210db30), 1);
    } else {
        func_020b9c4c(DS_ADDR(data_0210db30), 0);
    }
    func_02063b94(DS_ADDR(data_02104434));
    func_020b9c90(DS_ADDR(data_0210db30));

    if ((DS_GLOBAL(u32, data_027e02a8) & 0x40u) != 0 &&
        (u32)(DS_FIELD_R(s32, self_va, 0x08) - 0xe) <= 1u) {
        ds_ptr vobj = DS_FIELD_R(ds_ptr, DS_ADDR(data_021092f4), 0x00);
        DS_VCALL(vobj, 24, void (*)(ds_ptr, s32), vobj, 1);
    }

    /* Type 6: refresh slots 0 and 1 whose row value differs from the slot's
     * own byte at 0x6bb, skipping the value 100. */
    if (DS_FIELD_R(s32, self_va, 0x08) == 6) {
        u32 ridx = DS_FIELD_R(u8, DS_ADDR(data_02104364), 0x4e);
        ds_ptr row = DS_ADDR(data_02104388) + ridx * 12u;
        for (i = 0; i < 2; i++) {
            ds_ptr e = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4c + (u32)i * 4u);
            if (e != 0) {
                /* ARM: addne r0, r5, r6, lsl #1 ; ldrhne r2, [r0, #4].
                 * The coordinator's frozen ARM width set is byte/word only,
                 * so read the row slot as a word and keep the low 16 bits. */
                u32 v = DS_FIELD_R(u32, row, 4u + (u32)i * 2u) & 0xffffu;
                if (v != 100u && v != (u32)DS_FIELD_R(u8, e, 0x6bb)) {
                    game_party_swap_slot_character(DS_ADDR(data_0210930c), (s32)i, (s32)v);
                }
            }
        }
    }

    if (DS_FIELD_R(s32, self_va, 0x08) == 0x10) {
        func_0208cfb0(DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a));
        func_020a99bc(game_camera_get(), 6);
        {
            ds_ptr p = game_camera_get();
            DS_FIELD_W(u8, p, 0x25c, 1);
        }
    } else {
        func_0208cfb0(DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a));
    }

    for (i = 0; i < 4; i++) {
        ds_ptr e = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4c + (u32)i * 4u);
        if (e != 0 && DS_FIELD_R(u8, self_va, 0xbc) == 0) {
            func_02093690(DS_ADDR(data_0210930c), e);
        }
    }

    if (DS_FIELD_R(s32, self_va, 0x08) == 0xe || DS_FIELD_R(s32, self_va, 0x08) == 0x12) {
        func_02089c88(DS_ADDR(data_02104df4));
    } else if (DS_FIELD_R(s32, self_va, 0x08) == 0xf) {
        func_020897f8(DS_ADDR(data_02104df4));
    } else if (DS_FIELD_R(s32, self_va, 0x08) == 4) {
        func_02089e60(DS_ADDR(data_02104df4));
    }

    if (DS_FIELD_R(s32, self_va, 0x08) != 0x10 && DS_FIELD_R(s32, DS_ADDR(data_02102900), 0x68) != 0x1e &&
        game_inner_id() != 0x1e && game_save_is_extra_enabled(DS_ADDR(data_02104d90), 4) == 0) {
        func_0208aaf0(self_va + 0x2cu);
    } else {
        func_0208bf74(self_va + 0x2cu);
    }

    DS_FIELD_W(u8, DS_ADDR(data_02106d90), 0xba4, func_02093f94(game_world_get_level_id(DS_ADDR(data_0210930c))));

    if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 4) != 0) {
        func_0206adbc(DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad4));
    }

    if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 6) != 0) {
        func_020aca00(DS_ADDR(data_027e0874), 0xb);
    } else if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 2) != 0 ||
               (DS_GLOBAL(u32, data_02104d90) & 2u) != 0) {
        func_020aca00(DS_ADDR(data_027e0874), 0xc);
    } else if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 5) != 0) {
        func_020aca00(DS_ADDR(data_027e0874), 9);
    }

    if (game_inner_id() != 0x1e && DS_FIELD_R(s32, DS_ADDR(data_02102900), 0x68) != 0x1e) {
        if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 7) != 0) {
            func_0208d478(DS_ADDR(data_021093a0), 1);
        } else if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 8) != 0) {
            func_0208d478(DS_ADDR(data_021093a0), 2);
        } else if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 5) != 0) {
            func_0208d478(DS_ADDR(data_021093a0), 0);
        }
    }

    game_state_queue_slot_message(DS_ADDR(data_02102900), 1, 0x13, 1, DS_FIELD_R(s32, self_va, 0x0c));
}
