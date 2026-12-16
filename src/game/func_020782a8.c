/* Converted from lsw2-cpp (func_020782a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020782a8 (528 bytes).
 *
 * DS_GLOBAL(struct S_020782a8_Data, data_021044a4) is the shared timer/state block (bit field flags in the first
 * byte, signed 16-bit times at 0x2a and 0x2c).  DS_ADDR(data_020ee2da) is a read-only
 * table of three 8-byte entries of four 16-bit values; an entry matches when
 * the first time is in [f0, f0+f2) and the second time is in [f1, f1+f3).
 * The matching entry selects one of three reactions, otherwise the reaction
 * is chosen from the flag bits of DS_GLOBAL(s32, data_021027f8).
 */
typedef struct S_020782a8_Data {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 pad[0x29];
    s16 f2a;
    s16 f2c;} S_020782a8_Data;

typedef struct S_020782a8_Entry {
    u16 f0;
    u16 f1;
    u16 f2;
    u16 f3;} S_020782a8_Entry;

typedef struct {
    u8 pad[0xd2];
    s8 f_d2;
    u8 f_d3;
    u8 f_d4;} S_020782a8_Self;

s32 func_020782a8(ds_ptr self_va) {
    S_020782a8_Self *self = (self_va != 0u) ? DS_PTR(S_020782a8_Self, self_va) : NULL;
    s32 idx;
    s32 i;
    s32 ok;
    u16 y;

    if (DS_GLOBAL(struct S_020782a8_Data, data_021044a4).b4) {
        idx = 3;
        ok  = 0;
        y   = (u16) (s16) (s32) DS_GLOBAL(struct S_020782a8_Data, data_021044a4).f2c;
        for (i = 0; i < 3; i++) {
            S_020782a8_Entry *e = &DS_PTR(S_020782a8_Entry, DS_ADDR(data_020ee2da))[i];
            u16 g3 = e->f3;
            u16 g2 = e->f2;
            u16 g1 = e->f1;
            u16 g0 = e->f0;
            if ((u32) (u16) (s16) (s32) DS_GLOBAL(struct S_020782a8_Data, data_021044a4).f2a >= (u32) g0 &&
                (s32) (u16) (s16) (s32) DS_GLOBAL(struct S_020782a8_Data, data_021044a4).f2a < (s32) ((u32) g0 + (u32) g2) && (u32) y >= (u32) g1 &&
                (s32) y < (s32) ((u32) g1 + (u32) g3)) {
                idx = i;
                i   = 3; /* leave the search loop */
            }
        }
        if (idx == 3) {
            return 0;
        }
        /* the original listed the cases in this order */
        switch (idx) {
            case 1:
                self->f_d3 = 0xd;
                self->f_d4 = 0;
                func_0207a230(self_va);
                ok = 1;
                game_audio_play_sfx(0xb6, 0);
                break;
            case 0:
                self->f_d3 = 0xd;
                self->f_d4 = 1;
                func_0207a3e0(self_va);
                ok = 1;
                game_audio_play_sfx(0xb6, 0);
                break;
            case 2:
                func_020771bc(self_va, self->f_d2);
                ok = 1;
                game_audio_play_sfx(0xb4, 0);
                break;
        }
        if (ok) {
            return 1;
        }
    }
    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x10, 4)) {
        self->f_d3 = 0xd;
        self->f_d4 = 0;
        func_0207a230(self_va);
        game_audio_play_sfx(0xb6, 0);
        return 1;
    }
    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x20, 4)) {
        self->f_d3 = 0xd;
        self->f_d4 = 1;
        func_0207a3e0(self_va);
        game_audio_play_sfx(0xb6, 0);
        return 1;
    }
    if (!game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x01, 4)) {
        return 0;
    }
    func_020771bc(self_va, self->f_d2);
    game_audio_play_sfx(0xb4, 0);
    return 1;
}
