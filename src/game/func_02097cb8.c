/* Converted from lsw2-cpp (func_02097cb8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Byte offsets / constants taken verbatim from the frozen ARM (ARM mode, 4
 * bytes per instruction; every bl relocation offset matches line*4):
 *   ldr r0, [r4, #4]                 Ctx.mode       = 0x04
 *   str r1, [r0, #132] / [r0, #100]  Ctx.w84 / w64  = 0x84 / 0x64
 *   ldr r0, [r0, #4]                 Mode.id        = 0x04
 *   ldr r0, [r0, #104]               World.game     = 0x68
 *   ldr r0, [r0, #76]                World.objs     = 0x4c (lsl #2 stride)
 *   ldr r0, [r0, #908]               Game.s38c      = 0x38c
 *   ldrb r1, [r1, #1146]             Game.b47a      = 0x47a
 *   ldr r0, [r0, #4]                 Sub38c.p4      = 0x04
 *   strb r2, [r1, #80] / [r1, #81]   State.b50/b51  = 0x50 / 0x51
 *   ldr r1, [r0] / bic #1 / orr #1   State.flag     = 0x00 (bit 0)
 *   add r0,r6,r8,lsl#1; +0x4000;
 *     ldrb [r0,#884] / [r0,#885]     State.pairs[i].a/b = 0x4374 / 0x4375
 *   add r7, r7, #20                  Entry stride   = 0x14
 *   ldrb [r7] / [r7,#1] / ldrsh [r7,#2] type/mode/value = 0/1/2
 *   ldrb r0, [r4, #41]               Cfg.count      = 0x29
 *   ldr ip, [ip, #36]                vtable byte off= 0x24
 *   add r1, r0, #96                  Obj.pos        = 0x60
 *   ldrb r2, [r2, #1723]             Obj.b6bb       = 0x6bb
 */

enum {
    CTX_MODE       = 0x04,
    CTX_W64        = 0x64,
    CTX_W84        = 0x84,
    MODE_ID        = 0x04,
    WORLD_GAME     = 0x68,
    WORLD_OBJS     = 0x4c,
    GAME_S38C      = 0x38c,
    GAME_B47A      = 0x47a,
    SUB38C_P4      = 0x04,
    STATE_B50      = 0x50,
    STATE_B51      = 0x51,
    STATE_PAIRS_A  = 0x4374,
    STATE_PAIRS_B  = 0x4375,
    ENTRY_TYPE     = 0x00,
    ENTRY_MODE     = 0x01,
    ENTRY_VALUE    = 0x02,
    ENTRY_STRIDE   = 0x14,
    CFG_COUNT      = 0x29,
    OBJ_POS        = 0x60,
    OBJ_B6BB       = 0x6bb,
    OBJ_VCALL_SLOT = 0x24
};

enum {
    MODE_ID_BUSY = 0x1e,
    RANGE_FIRST  = 9,
    RANGE_LAST   = 14,
    ENTRY_COUNT  = 100
};

static void reset_state(void)
{
    func_02088b78(DS_ADDR(data_02104df4));
    DS_FIELD_W(u8, DS_ADDR(data_02104d90), STATE_B50, 0);
    DS_FIELD_W(s8, DS_ADDR(data_02104d90), STATE_B51, -1);
}

static void start_mode(u32 arg1, s32 arg2, s32 arg4)
{
    if (arg4 != 0) {
        func_0206dd60();
        game_state_request_transition(DS_ADDR(data_02102900), 0x1e, 1, 0, 0, 0);
    }
    game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 4, (s32)arg1, arg2);
    if (arg4 != 0) {
        DS_FIELD_W(s32, DS_ADDR(data_02102900), CTX_W84, 1);
        DS_FIELD_W(s32, DS_ADDR(data_02102900), CTX_W64, 1);
    }
}

void func_02097cb8(u32 arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    ds_ptr ctx = DS_ADDR(data_02102900);
    ds_ptr mode = DS_FIELD_R(ds_ptr, ctx, CTX_MODE);
    s32 id = (mode != 0) ? DS_FIELD_R(s32, mode, MODE_ID) : 0;

    if (id == MODE_ID_BUSY) {
        return;
    }
    if (arg3 != 0) {
        ds_ptr world = DS_ADDR(data_0210930c);
        ds_ptr game = DS_FIELD_R(ds_ptr, world, WORLD_GAME);
        ds_ptr s38c = DS_FIELD_R(ds_ptr, game, GAME_S38C);
        ds_ptr p4 = DS_FIELD_R(ds_ptr, s38c, SUB38C_P4);
        func_020675d8(p4 + 0x28u, arg3);
    }
    if (!(arg0 >= (u32)RANGE_FIRST && arg0 <= (u32)RANGE_LAST) &&
        (arg1 >= (u32)RANGE_FIRST && arg1 <= (u32)RANGE_LAST)) {
        ds_ptr state = DS_ADDR(data_02104d90);
        ds_ptr world = DS_ADDR(data_0210930c);
        ds_ptr entry = DS_ADDR(data_020eedac);
        u32 i;

        reset_state();
        func_0207c450(DS_ADDR(data_02104d5c));
        for (i = 0; i < (u32)ENTRY_COUNT; i++, entry = entry + (u32)ENTRY_STRIDE) {
            u8 type;

            if (func_02086588((s32)state, (s32)i) != 0) {
                continue;
            }
            if (game_save_is_character_unlocked((s32)state, (s32)i) != 0) {
                continue;
            }
            type = DS_FIELD_R(u8, entry, ENTRY_TYPE);
            if (((type == 5u && func_0208c6dc(DS_ADDR(data_02104dc4),
                     (u32)DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, world, WORLD_GAME),
                                     GAME_B47A)) != 0) || type == 4u) &&
                DS_FIELD_R(s16, entry, ENTRY_VALUE) ==
                    (s16)DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, world, WORLD_GAME), GAME_B47A)) {
                if (game_save_is_character_unlocked((s32)state, (s32)i) != 0) {
                    continue;
                }
                if (DS_FIELD_R(u8, entry, ENTRY_MODE) == 1u) {
                    game_save_unlock_character(state, (s32)i);
                } else if (DS_FIELD_R(u8, entry, ENTRY_MODE) == 0u) {
                    game_save_set_character_purchasable(state, (s32)i);
                }
            } else if (DS_FIELD_R(u8, state, STATE_PAIRS_A + (u32)i * 2u) != 0 &&
                       type == 2u) {
                if (game_save_is_character_unlocked((s32)state, (s32)i) != 0) {
                    continue;
                }
                if (DS_FIELD_R(u8, entry, ENTRY_MODE) == 1u) {
                    game_save_unlock_character(state, (s32)i);
                    func_0207c478(DS_ADDR(data_02104d5c), (s32)i);
                } else if (DS_FIELD_R(u8, entry, ENTRY_MODE) == 0u) {
                    game_save_set_character_purchasable(state, (s32)i);
                }
            } else if (DS_FIELD_R(u8, state, STATE_PAIRS_B + (u32)i * 2u) != 0 &&
                       type == 1u) {
                if (game_save_is_character_unlocked((s32)state, (s32)i) != 0) {
                    continue;
                }
                if (DS_FIELD_R(u8, entry, ENTRY_MODE) == 1u) {
                    game_save_unlock_character(state, (s32)i);
                    func_0207c478(DS_ADDR(data_02104d5c), (s32)i);
                } else if (DS_FIELD_R(u8, entry, ENTRY_MODE) == 0u) {
                    game_save_set_character_purchasable(state, (s32)i);
                }
            }
        }
        func_0208642c((s32)state);
        DS_FIELD_W(u32, state, 0, (DS_FIELD_R(u32, state, 0) & ~1u) | 1u);
        for (i = 0; i < (u32)DS_FIELD_R(u8, DS_ADDR(data_021027f8), CFG_COUNT); i++) {
            ds_ptr obj = DS_FIELD_R(ds_ptr, world, (u32)WORLD_OBJS + (u32)i * 4u);
            DS_VCALL(obj, 0x24, void (*)(ds_ptr, s32, s32, s32, s32),
                     obj, 0, 0, 1, 0);
            /* Inlined copy_vec3: ARM cmp r1,r5 then three ldr/str word copies. */
            {
                ds_ptr dst = obj + (u32)OBJ_POS;
                ds_ptr src = DS_ADDR(data_020ff9b4);
                if (dst != src) {
                    DS_FIELD_W(s32, dst, 0, DS_FIELD_R(s32, src, 0));
                    DS_FIELD_W(s32, dst, 4, DS_FIELD_R(s32, src, 4));
                    DS_FIELD_W(s32, dst, 8, DS_FIELD_R(s32, src, 8));
                }
            }
        }
        {
            ds_ptr obj0 = DS_FIELD_R(ds_ptr, world, (u32)WORLD_OBJS);
            DS_FIELD_W(s32, DS_ADDR(data_02104d5c), 0,
                       (s32)DS_FIELD_R(u8, obj0, OBJ_B6BB));
        }
        /* Frozen ARM order: bl func_02093fd0(arg1) -> str r0,[sp] -> bl func_0205ecc4(0x33),
         * then bl func_02093fd0(arg1) -> str r0,[sp] -> bl func_0205ecc4(0x34).
         * Hoist the nested calls so source order matches the ARM call order exactly. */
        {
            s32 id1 = func_02093fd0((s32)arg1);
            game_state_request_transition(DS_ADDR(data_02102900), 0x33, 0, 4, id1, (s32)arg0);
        }
        {
            s32 id2 = func_02093fd0((s32)arg1);
            game_state_request_transition(DS_ADDR(data_02102900), 0x34, 1, 4, id2, (s32)arg0);
        }
        return;
    }
    if (arg0 >= (u32)RANGE_FIRST && arg0 <= (u32)RANGE_LAST) {
        if (func_02093fd0((s32)arg0) != func_02093fd0((s32)arg1)) {
            reset_state();
        } else {
            func_02088b84(DS_ADDR(data_02104df4), (u8)(arg0 & 0xffu));
        }
        start_mode(arg1, arg2, arg4);
    } else {
        if (func_02093fd0((s32)arg0) != func_02093fd0((s32)arg1)) {
            reset_state();
        }
        func_02088b84(DS_ADDR(data_02104df4), (u8)(arg0 & 0xffu));
        start_mode(arg1, arg2, arg4);
    }
}
