/* Converted from lsw2-cpp (func_020687b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad[0x14];
    u32 f14;} Ent;

typedef struct {
    u8 pad0[0xc];
    ds_ptr tab;
    u8 pad1[0xc];
    s32 f1c;
    s32 f20;
    u8 pad2[0x11];
    u8 f35;
    u8 f36;
    u8 f37;} Obj;

typedef struct {
    u8 pad0[8];
    volatile u16 code;
    volatile u8 idx;
    u8 pad1[1];} Rec;

#define SETTOP(x, v) ((x) = (((x) & ~0xf000u) | (v)))

void func_020687b4(ds_ptr a0_va, s32 arg1) {
    Obj *a0 = (a0_va != 0u) ? DS_PTR(Obj, a0_va) : NULL;
    ds_ptr mark = ds_stack_mark();
    u8 letter;
    ds_ptr tbl_va;
    u8 *tbl;
    s32 idx;
    u8 idxv;
    u16 c;

    tbl_va = DS_ADDR(data_020eddb2) + (u32) a0->f20 * 8u;
    tbl = DS_PTR(u8, tbl_va);
    letter = tbl[arg1];

    if (a0->f35 != 0) {
        if (arg1 == (s32) DS_PTR(u8, DS_ADDR(data_021027f8))[0x2a]) {
            if (a0->f36 == 0xff) {
                ds_stack_restore(mark);
                return;
            }
            idx = a0->f36 + 2;
            {
                ds_ptr e_va = DS_FIELD_R(ds_ptr, a0->tab, (u32) idx * 4u);
                u32 f14 = DS_FIELD_R(u32, e_va, 0x14);
                SETTOP(f14, 0xf000u);
                DS_FIELD_W(u32, e_va, 0x14, f14);
            }
            ds_stack_restore(mark);
            return;
        }
        if (a0->f36 != 0xff) {
            idx = a0->f36 + 2;
            {
                ds_ptr e_va = DS_FIELD_R(ds_ptr, a0->tab, (u32) idx * 4u);
                u32 f14 = DS_FIELD_R(u32, e_va, 0x14);
                SETTOP(f14, 0xf000u);
                DS_FIELD_W(u32, e_va, 0x14, f14);
            }
        }
        idx = arg1 + 2;
        {
            ds_ptr e_va = DS_FIELD_R(ds_ptr, a0->tab, (u32) idx * 4u);
            u32 f14 = DS_FIELD_R(u32, e_va, 0x14);
            SETTOP(f14, 0xd000u);
            DS_FIELD_W(u32, e_va, 0x14, f14);
        }
        game_audio_play_sfx(0xb6, 0);
    } else {
        if (game_save_is_character_unlocked(DS_ADDR(data_02104d90), letter) != 0) {
            game_audio_play_sfx(0xb6, 0);
            if (a0->f36 != 0xff) {
                if (game_save_is_character_unlocked(DS_ADDR(data_02104d90), tbl[a0->f36]) != 0) {
                    idx = a0->f36 + 2;
                    {
                        ds_ptr e_va = DS_FIELD_R(ds_ptr, a0->tab, (u32) idx * 4u);
                        u32 f14 = DS_FIELD_R(u32, e_va, 0x14);
                        SETTOP(f14, 0xf000u);
                        DS_FIELD_W(u32, e_va, 0x14, f14);
                    }
                }
            }
            idx = arg1 + 2;
            {
                ds_ptr e_va = DS_FIELD_R(ds_ptr, a0->tab, (u32) idx * 4u);
                u32 f14 = DS_FIELD_R(u32, e_va, 0x14);
                SETTOP(f14, 0xd000u);
                DS_FIELD_W(u32, e_va, 0x14, f14);
            }
        } else {
            game_audio_play_sfx(0xb7, 0);
        }
    }

    if (a0->f36 != (u8) arg1) {
        ds_stack_restore(mark);
        return;
    }
    if (a0->f35 != 0) {
        if (func_02068b90((s32) a0_va, arg1) == 0) {
            ds_stack_restore(mark);
            return;
        }
        idx = arg1 + 2;
        {
            ds_ptr e_va = DS_FIELD_R(ds_ptr, a0->tab, (u32) idx * 4u);
            u32 f14 = DS_FIELD_R(u32, e_va, 0x14);
            SETTOP(f14, 0xf000u);
            DS_FIELD_W(u32, e_va, 0x14, f14);
        }
        ds_stack_restore(mark);
        return;
    }
    if (game_save_is_character_unlocked(DS_ADDR(data_02104d90), letter) != 0) {
        if (func_02068780(a0_va) != 0 || a0->f1c == -1) {
            if (DS_GLOBAL(s32, data_027e02a4) == 0) {
                DS_GLOBAL(s32, data_027e02a4) = 1;
            } else {
                DS_GLOBAL(s32, data_027e02a4) = 0;
            }
            if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
                ds_ptr rec_va = ds_stack_alloc(sizeof(Rec));
                Rec *rec = DS_PTR(Rec, rec_va);
                idxv = DS_PTR(u8, DS_ADDR(data_021027f8))[0x2a];
                rec->idx = idxv;
                rec->code = letter;
                if (idxv == 1) {
                    c = rec->code;
                    if (c == 0x49) {
                        rec->code = 0x4c;
                    } else if (c == 0x4a) {
                        rec->code = 0x4d;
                    } else if (c == 0x4b) {
                        rec->code = 0x4e;
                    }
                }
                func_020b04f0(DS_ADDR(data_0210794c), 7, rec_va, 0xff);
                ds_stack_restore(mark);
            } else {
                ds_ptr obj;
                game_party_swap_slot_character(DS_ADDR(data_0210930c), DS_PTR(u8, DS_ADDR(data_021027f8))[0x2a], letter);
                obj = DS_PTR(ds_ptr, DS_ADDR(data_02109358))[DS_PTR(u8, DS_ADDR(data_021027f8))[0x2a]];
                if (DS_PTR(u8, obj)[0x40] == 0) {
                    if (DS_PTR(u8, obj)[0x6bb] < 0x54 || DS_PTR(u8, obj)[0x6bb] > 0x63) {
                        func_02004b78(obj, 0xd);
                    }
                }
            }
            if (DS_GLOBAL(s32, data_027e02a4) == 0) {
                DS_GLOBAL(s32, data_027e02a4) = 1;
            } else {
                DS_GLOBAL(s32, data_027e02a4) = 0;
            }
        } else {
            func_02088b78(DS_ADDR(data_02104df4));
            DS_FIELD_W(u16, DS_ADDR(data_02106f90), 0x48, letter);
            DS_FIELD_W(u16, DS_ADDR(data_02106f90), 0x88, func_020870d0(DS_ADDR(data_02104d90)));
            DS_FIELD_W(u8, DS_ADDR(data_02106d90), 0x263, 1);
            DS_FIELD_W(u8, DS_ADDR(data_02106d90), 0x2a3, 1);
            DS_FIELD_W(u8, DS_ADDR(data_02106d90), 0x262, 4);
            DS_FIELD_W(u8, DS_ADDR(data_02106d90), 0x2a2, 4);
            DS_FIELD_W(s8, DS_ADDR(data_02104d90), 0x50, 0);
            DS_FIELD_W(s8, DS_ADDR(data_02104d90), 0x51, -1);
            game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 4, a0->f1c, a0->f37);
            game_state_queue_slot_message(DS_ADDR(data_02102900), 1, 0x1c, 0);
            game_state_queue_slot_message(DS_ADDR(data_02102900), 1, 0xb, 0);
        }
        idx = arg1 + 2;
        {
            ds_ptr e_va = DS_FIELD_R(ds_ptr, a0->tab, (u32) idx * 4u);
            u32 f14 = DS_FIELD_R(u32, e_va, 0x14);
            SETTOP(f14, 0xf000u);
            DS_FIELD_W(u32, e_va, 0x14, f14);
        }
        a0->f36 = 0xff;
    } else {
        game_audio_play_sfx(0xb7, 0);
    }
    ds_stack_restore(mark);
}
