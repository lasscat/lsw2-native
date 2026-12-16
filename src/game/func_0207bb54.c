/* Converted from lsw2-cpp (func_0207bb54) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * func_0207bb54: per-frame input step of a three-slot menu with a back entry
 * (entry 3); self->sel is the selected entry.  Runs only while self->state is
 * 2.
 *
 * self->sub == 1, or sub == 0 with self->mode == 1 (the latter first copies
 * the 6-byte record DS_GLOBAL(Stats, data_02104d48) into DS_ADDR(data_02104de2)[sel], calls
 * func_02086458(DS_ADDR(data_02104d90), sel + SLOT_BIT_BASE), stores sel +
 * SLOT_BIT_BASE at DS_GLOBAL(Data6f90, data_02106f90) + 0x48, writes four bytes of DS_GLOBAL(Game, data_02106d90)
 * and stops unless func_02085cb0(DS_ADDR(data_02104d90), 1) returns nonzero): sends
 * the same two func_0205ecc4(DS_ADDR(data_02102900), ...) requests that
 * func_0207c118 sends when mode is 0.
 *
 * Otherwise, touch (DS_GLOBAL(Touch, data_021044a4) bit 2): the x/y point is hit-tested against
 * the ENTRY_COUNT rects of DS_ADDR(data_020efee8).  Touching another entry plays
 * VOICE_MOVE, selects it with func_0207c1b0 and reloads self->timer with
 * HOLD_TICKS; staying on the selected entry counts the timer down and at 0
 * (or at once with bit 4 set) plays VOICE_ACCEPT and activates the entry:
 * func_0207c118 for ENTRY_BACK, else func_0207c054.
 *
 * No touch: the timer is reloaded and the current key record of
 * DS_GLOBAL(u8, data_021027f8) is tested by func_0205d0d0 (NDS keypad bits).  On the back
 * entry A or B goes back and Up moves to the first selectable slot; on a
 * slot A activates, B goes back, Left/Right step to the previous/next
 * selectable slot with wrap-around and Down selects the back entry.  A slot
 * is selectable when mode is nonzero or its bit (slot + SLOT_BIT_BASE) is
 * set (func_02086534 on DS_GLOBAL(u8, data_02104d90)).
 */
typedef struct {
    u16 x;
    s16 y;} Point;

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;} Rect;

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
    u16 x;
    u16 y;} Touch;

typedef struct {
    u8 v[6];} Stats;

typedef struct {
    u8 pad0[0x48];
    u16 f48;} Data6f90;

typedef struct {
    u8 pad0[0x262];
    u8 f262;
    u8 f263;
    u8 pad264[0xbb2 - 0x264];
    u8 fbb2;
    u8 fbb3;} Game;

typedef struct {
    u8 pad0[0xdc];
    u8 sel;   /* selected entry (0..2 slot, 3 back) */
    u8 mode;
    u8 state;
    u8 sub;
    u8 timer; /* touch hold countdown */} Obj;

enum {
    STATE_ACTIVE  = 2,    /* self->state value this step runs in */
    ENTRY_COUNT   = 4,    /* entries and touch rects */
    ENTRY_BACK    = 3,    /* back entry; slots are 0..2 */
    LAST_SLOT     = 2,
    CUR_RECORD    = 4,    /* func_0205d0d0 record index: current record */
    HOLD_TICKS    = 10,   /* steps the touch must stay on an entry */
    SLOT_BIT_BASE = 0x49, /* bit index of slot 0 in DS_GLOBAL(u8, data_02104d90) */
    KEY_A         = 0x1,
    KEY_B         = 0x2,
    KEY_A_B       = 0x3,
    KEY_RIGHT     = 0x10,
    KEY_LEFT      = 0x20,
    KEY_UP        = 0x40,
    KEY_DOWN      = 0x80,
    VOICE_ACCEPT  = 0xB4,
    VOICE_MOVE    = 0xB6,
};

static inline void send_requests(void) {
    game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 4, 0xe, 1);
    game_state_request_transition(DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
}

void game_customizer_update_slot_menu(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    Point pt;
    s32 idx;
    ds_ptr mark;
    ds_ptr idx_slot;
    s32 *idxp;

    if (self->state != STATE_ACTIVE) {
        return;
    }
    if (self->sub == 0) {
        if (self->mode == 0) {
        } else if (self->mode == 1) {
            {
                Stats *dst = DS_PTR(Stats, (u32)DS_ADDR(data_02104de2) + (u32)self->sel * (u32)sizeof(Stats));
                dst->v[0]  = DS_GLOBAL(Stats, data_02104d48).v[0];
                dst->v[1]  = DS_GLOBAL(Stats, data_02104d48).v[1];
                dst->v[2]  = DS_GLOBAL(Stats, data_02104d48).v[2];
                dst->v[3]  = DS_GLOBAL(Stats, data_02104d48).v[3];
                dst->v[4]  = DS_GLOBAL(Stats, data_02104d48).v[4];
                dst->v[5]  = DS_GLOBAL(Stats, data_02104d48).v[5];
            }
            game_save_unlock_character(DS_ADDR(data_02104d90), self->sel + SLOT_BIT_BASE);
            DS_GLOBAL(Data6f90, data_02106f90).f48  = (u16)(self->sel + SLOT_BIT_BASE);
            DS_GLOBAL(Game, data_02106d90).f262 = 4;
            DS_GLOBAL(Game, data_02106d90).f263 = 1;
            DS_GLOBAL(Game, data_02106d90).fbb2 = 0xe;
            DS_GLOBAL(Game, data_02106d90).fbb3 = 0;
            if (game_save_try_store_active_slot(DS_ADDR(data_02104d90), 1) == 0) {
                return;
            }
            send_requests();
            return;
        }
    } else if (self->sub == 1) {
        send_requests();
        return;
    }

    mark = ds_stack_mark();
    idx_slot = ds_stack_alloc(sizeof(s32));
    idxp = DS_PTR(s32, idx_slot);
    *idxp = ENTRY_COUNT;

    if (DS_GLOBAL(Touch, data_021044a4).b2) {
        pt.x = DS_GLOBAL(Touch, data_021044a4).x;
        pt.y = DS_GLOBAL(Touch, data_021044a4).y;
        if (game_touch_hit_test_rects((s32)DS_ADDR(data_021044a4),
                          (s32)((u32)pt.x | ((u32)(u16)pt.y << 16)),
                          DS_ADDR(data_020efee8), ENTRY_COUNT, idx_slot) == 0) {
            ds_stack_restore(mark);
            return;
        }
        idx = *idxp;
        if (self->sel == idx) {
            if (!DS_GLOBAL(Touch, data_021044a4).b4) {
                if (--self->timer != 0) {
                    ds_stack_restore(mark);
                    return;
                }
            }
            game_audio_play_sfx(VOICE_ACCEPT, 0);
            if (idx == ENTRY_BACK) {
                func_0207c118(self_va);
            } else {
                func_0207c054(self_va);
            }
        } else {
            game_audio_play_sfx(VOICE_MOVE, 0);
            func_0207c1b0(self_va, idx);
            self->timer = HOLD_TICKS;
        }
        ds_stack_restore(mark);
        return;
    }

    self->timer = HOLD_TICKS;
    if (self->sel == ENTRY_BACK) {
        if (game_input_is_just_pressed(DS_ADDR(data_021027f8), KEY_A_B, CUR_RECORD)) {
            func_0207c118(self_va);
        } else if (game_input_is_just_pressed(DS_ADDR(data_021027f8), KEY_UP, CUR_RECORD)) {
            s32 slot;
            game_audio_play_sfx(VOICE_MOVE, 0);
            for (slot = 0; self->mode == 0 && !game_save_is_character_unlocked(DS_ADDR(data_02104d90), slot + SLOT_BIT_BASE); slot++) {
            }
            func_0207c1b0(self_va, slot);
        }
    } else if (game_input_is_just_pressed(DS_ADDR(data_021027f8), KEY_A, CUR_RECORD)) {
        func_0207c054(self_va);
    } else if (game_input_is_just_pressed(DS_ADDR(data_021027f8), KEY_B, CUR_RECORD)) {
        func_0207c118(self_va);
    } else if (game_input_is_just_pressed(DS_ADDR(data_021027f8), KEY_LEFT, CUR_RECORD)) {
        s32 slot;
        game_audio_play_sfx(VOICE_MOVE, 0);
        slot = self->sel;
        do {
            if (--slot < 0) {
                slot = LAST_SLOT;
            }
        } while (self->mode == 0 && !game_save_is_character_unlocked(DS_ADDR(data_02104d90), slot + SLOT_BIT_BASE));
        func_0207c1b0(self_va, slot);
    } else if (game_input_is_just_pressed(DS_ADDR(data_021027f8), KEY_RIGHT, CUR_RECORD)) {
        s32 slot;
        game_audio_play_sfx(VOICE_MOVE, 0);
        slot = self->sel;
        do {
            if (++slot >= ENTRY_BACK) {
                slot = 0;
            }
        } while (self->mode == 0 && !game_save_is_character_unlocked(DS_ADDR(data_02104d90), slot + SLOT_BIT_BASE));
        func_0207c1b0(self_va, slot);
    } else if (game_input_is_just_pressed(DS_ADDR(data_021027f8), KEY_DOWN, CUR_RECORD)) {
        game_audio_play_sfx(VOICE_MOVE, 0);
        func_0207c1b0(self_va, ENTRY_BACK);
    }
    ds_stack_restore(mark);
}
