/* Converted from lsw2-cpp (func_0208e514) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0208e514 (716 bytes).
 *
 * func_0208e514: per-frame update of the text menu whose glyph list is built
 * by func_0208e874 (same UnkFile layout).
 *
 * Steps:
 *  1. Bail out while func_02060198(DS_ADDR(data_02102900)) reports non-zero.
 *  2. flag_e3 == 1: hand over to func_0208ea58 and stop.
 *  3. flag_e0 set: once flags bit 2 is raised, clear it and flag_e0, rebuild
 *     the list (func_0208e874(self, 1)), set bit 0 of menu->flags, centre the
 *     text horizontally ((0x6c - width / 2) << 12, fx32) and re-register
 *     with DS_GLOBAL(s32, data_02102900).
 *  4. Otherwise, unless DS_GLOBAL(u32, data_027e02a8) & 0x30, hit-test the stored position
 *     (DS_GLOBAL(Data, data_021044a4).f2a/f2c, only when bit b2 is set) against each of the
 *     `count` entries: an enabled entry already selected (or one whose
 *     halfword at +2 is >= 10) plays 0xb4 and calls func_0208ea58; another
 *     enabled entry becomes `sel`, plays 0xb6 and rebuilds the list.
 *  5. With no hit: func_02093bd8 -> 0xb4, sel = 0, func_0208ea58;
 *     func_0205cfe8 moved `sel` within [0, count) -> 0xb6 and rebuild;
 *     func_0205d0d0(.., 1, 4) -> 0xb4 and func_0208ea58.
 */
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 pad[0x29];
    u16 f2a;
    u16 f2c;} Data;

typedef struct {
    s16 x;
    s16 y;} Pos;

typedef struct {
    u8 unk_00[8];
    u32 flags;
    u8 unk_0c[0x40];
    s32 unk_4c;} UnkMenu;

typedef struct {
    u8 unk_00;
    u8 enabled;
    u16 unk_02;
    u8 unk_04[8];} UnkEntry;

typedef struct {
    u8 unk_00[0x20];
    u32 flags;
    u8 unk_24[4];
    u8 unk_28[8];
    ds_ptr menu;
    u8 unk_34[8];
    char text[0x5c];
    UnkEntry entries[6];
    u8 flag_e0;
    u8 flag_e1;
    u8 flag_e2;
    u8 flag_e3;
    u32 handle;
    u32 count;
    s32 sel;
    u32 unk_f0;} UnkFile;

void func_0208e514(ds_ptr self_va) {
    UnkFile *self = (self_va != 0u) ? DS_PTR(UnkFile, self_va) : NULL;
    ds_ptr mark;
    ds_ptr pos_va;
    ds_ptr menu_va;
    ds_ptr base;
    Pos *pos;
    s32 hit;
    u32 i;

    if (func_02060198(DS_ADDR(data_02102900)) != 0) {
        return;
    }
    if (self->flag_e3 == 1) {
        func_0208ea58(self_va);
        return;
    }
    func_02072f94();
    if (self->flag_e0 != 0) {
        if (!(self->flags & 4)) {
            return;
        }
        self->flags &= ~4;
        self->flag_e0 = 0;
        func_0205365c(self_va + 0x34, 0);
        func_0208e874(self_va, 1);
        menu_va = self->menu;
        DS_FIELD_W(u32, menu_va, 8, DS_FIELD_R(u32, menu_va, 8) | 1);
        DS_FIELD_W(s32, menu_va, 0x4c, (0x6c - func_02065840(self_va + 0x3c, game_text_decode_string(0x3c)) / 2) << 12);
        base = self_va;
        if (self_va != 0u) {
            base = self_va + 0x28;
        }
        func_020601f4(DS_ADDR(data_02102900), (s32) base, 1);
        func_020601d8(DS_ADDR(data_02102900), (s32) (self_va + 0x34), 1, 5, 0);
        return;
    }
    if (DS_GLOBAL(u32, data_027e02a8) & 0x30) {
        return;
    }
    mark  = ds_stack_mark();
    pos_va = ds_stack_alloc(sizeof(Pos));
    pos   = DS_PTR(Pos, pos_va);
    hit   = 0;
    pos->x = 0;
    pos->y = 0;
    if (DS_GLOBAL(Data, data_021044a4).b2) {
        pos->x = DS_GLOBAL(Data, data_021044a4).f2a;
        pos->y = DS_GLOBAL(Data, data_021044a4).f2c;
    }
    for (i = 0; i < self->count; i++) {
        if (func_02064a58(self_va + 0x98 + (u32) i * 12, pos_va) != 0) {
            if ((self->sel == i && self->entries[i].enabled != 0) || (s32) self->entries[i].unk_02 >= 10) {
                game_audio_play_sfx(0xb4, 0);
                func_0208ea58(self_va);
            } else if (self->sel != i && self->entries[i].enabled != 0) {
                self->sel = i;
                game_audio_play_sfx(0xb6, 0);
                func_0208e874(self_va, 0);
            }
            hit = 1;
            break;
        }
    }
    if (hit) {
        ds_stack_restore(mark);
        return;
    }
    if (func_02093bd8(DS_ADDR(data_0210930c)) != 0) {
        game_audio_play_sfx(0xb4, 0);
        self->sel = 0;
        func_0208ea58(self_va);
        ds_stack_restore(mark);
        return;
    }
    if (func_0205cfe8(DS_ADDR(data_021027f8), self_va + 0xec, 0, self->count, 4) != 0) {
        game_audio_play_sfx(0xb6, 0);
        func_0208e874(self_va, 0);
        ds_stack_restore(mark);
        return;
    }
    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 1, 4) != 0) {
        game_audio_play_sfx(0xb4, 0);
        func_0208ea58(self_va);
    }
    ds_stack_restore(mark);
}
