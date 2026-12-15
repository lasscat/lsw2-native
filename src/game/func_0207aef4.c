/* Converted from lsw2-cpp (func_0207aef4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 x;
    s16 y;} Point;

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;} Rect;

typedef struct {
    u8 pad0 : 4;
    u8 active : 1;
    u8 pad1 : 3;
    u8 pad01[0x29];
    u16 x;
    u16 y;} Touch;

typedef struct {
    u8 kind;
    u8 value;} Entry;

enum {
    NUM_SLOTS              = 5,
    NUM_VISIBLE_ROWS       = 4,
    NUM_ARROWS             = 2,
    SCROLL_STEP            = 5,
    ARROW_HIGHLIGHT_FRAMES = 6,
};

enum {
    ENTRY_TYPE_DEFAULTS = 0,
    ENTRY_CALL_0207B2C8 = 1,
    ENTRY_CALL_0207B240 = 2,
    ENTRY_SET_FLAG_400  = 3,
    ENTRY_SET_FLAG_800  = 4,
};

typedef struct {
    u8 pad00[0x8];
    s32 flags;} Item;

typedef struct {
    u8 pad00[0x1c];
    ds_ptr items[NUM_SLOTS];
    s32 top; /* first visible row (func_0207b49c) */
    s32 scroll; /* pixel offset of a scroll in progress, +-42 per row */
    s32 sel;
    s32 queued_dir; /* scroll direction requested mid-scroll */
    s32 count; /* number of entries */
    ds_ptr entries;
    s32 timers[2]; /* arrow button highlight countdowns */} Menu;

typedef struct {
    u8 pad000[0x1a8];
    u16 flags;
    u8 pad1aa[0x6bb - 0x1aa];
    u8 type;} Actor;

typedef struct {
    u8 a;
    u8 pad1[4];
    u8 b;} Stats;

typedef struct {
    u8 pad00[0x2a];
    u8 slot;} Game;

/*
 * Per-frame update of a scrolling touch-screen list (5 item slots, 4 visible
 * rows starting at menu->top; func_0207b49c/func_0207b540 own the scroll).
 * If the touch flag in DS_GLOBAL(Touch, data_021044a4) is set, its x/y point is hit-tested:
 *  - against the 4 row rects (DS_ADDR(data_020ee684)): the touched entry
 *    entries[top + row] is selected (sel) and applied to the actor taken from
 *    DS_ADDR(data_02109358)[DS_GLOBAL(Game, data_021027f8).slot] according to its kind byte;
 *  - else against the 2 arrow rects (DS_ADDR(data_020ee674)): that arrow's highlight
 *    countdown is armed and a scroll of -1 (arrow 0) or +1 is requested.
 * Then a scroll in progress moves 5 pixels toward 0; once within 5 it snaps,
 * clears bit 0 of the wrapped-around slot's item flags and starts any queued
 * scroll. Finally the arrow countdowns tick (func_0207b5dc(.., 0) on expiry)
 * and func_0207b540 lays out the slots.
 */
void func_0207aef4(ds_ptr menu_va) {
    Menu *menu = (menu_va != 0u) ? DS_PTR(Menu, menu_va) : NULL;
    s32 i;
    s32 pt;
    u16 pt_x;
    u16 pt_y;
    ds_ptr mark;
    ds_ptr idx_va;
    s32 *idxp;
    ds_ptr actor;
    ds_ptr entry_va;
    Entry *entry;

    /* ARM passes &idx (a stack local) as a ds_ptr to func_02064998. */
    mark = ds_stack_mark();
    idx_va = ds_stack_alloc((u32)sizeof(s32));
    idxp = DS_PTR(s32, idx_va);
    *idxp = 0;

    if (DS_GLOBAL(Touch, data_021044a4).active) {
        pt_x = DS_GLOBAL(Touch, data_021044a4).x;
        pt_y = DS_GLOBAL(Touch, data_021044a4).y;
        /* Point passed by value: x in low halfword, y in high halfword. */
        pt = (s32)(((u32)pt_y << 16) | (u32)pt_x);
        if (game_touch_hit_test_rects(DS_ADDR(data_021044a4), pt, DS_ADDR(data_020ee684), NUM_VISIBLE_ROWS, idx_va)) {
            s32 pos = menu->top + *idxp;
            if (pos >= menu->count) {
                goto tail;
            }
            menu->sel = pos;
            actor = DS_PTR(ds_ptr, DS_ADDR(data_02109358))[DS_GLOBAL(Game, data_021027f8).slot];
            if (actor == 0) {
                goto tail;
            }
            entry_va = DS_PTR(ds_ptr, menu->entries)[pos];
            entry = DS_PTR(Entry, entry_va);
            switch (entry->kind) {
                case ENTRY_TYPE_DEFAULTS: {
                    u8 a = 0xfa;
                    u8 b = 0x28;
                    s32 type = DS_PTR(Actor, actor)->type;
                    if (type != 0x4f) {
                        if (type >= 0x49 && type <= 0x4b) {
                            Stats *st = &DS_PTR(Stats, DS_ADDR(data_02104de2))[type - 0x49];
                            a = st->a;
                            b = st->b;
                        } else {
                            a = DS_PTR(u8, DS_ADDR(data_020eebbb))[type * 5];
                            b = DS_PTR(u8, DS_ADDR(data_020ef581))[type * 24];
                        }
                    }
                    func_0207b240((s32)menu_va, (s32)actor, 3, (s8)a);
                    if (b != 0x28) {
                        func_0207b2c8((s32)menu_va, actor, (s8)b);
                    }
                    DS_PTR(Actor, actor)->flags &= (u16)~0xc00;
                    break;
                }
                case ENTRY_CALL_0207B240: {
                    u8 v = entry->value;
                    func_0207b240((s32)menu_va, (s32)actor, func_0208da74((u32)v), (s8)v);
                    break;
                }
                case ENTRY_CALL_0207B2C8:
                    func_0207b2c8((s32)menu_va, actor, (s8)entry->value);
                    break;
                case ENTRY_SET_FLAG_400:
                    DS_PTR(Actor, actor)->flags |= 0x400;
                    break;
                case ENTRY_SET_FLAG_800:
                    DS_PTR(Actor, actor)->flags |= 0x800;
                    break;
            }
        } else if (game_touch_hit_test_rects(DS_ADDR(data_021044a4), pt, DS_ADDR(data_020ee674), NUM_ARROWS, idx_va)) {
            menu->timers[*idxp] = ARROW_HIGHLIGHT_FRAMES;
            func_0207b5dc(menu_va, *idxp, 1);
            if (*idxp == 0) {
                func_0207b49c(menu_va, -1);
            } else {
                func_0207b49c(menu_va, 1);
            }
        }
    }
tail:
    if (menu->scroll != 0) {
        s32 s = menu->scroll;
        if ((s < 0 ? -s : s) <= SCROLL_STEP) {
            DS_PTR(Item, menu->items[(menu->top + 4) % NUM_SLOTS])->flags &= ~1;
            menu->scroll = 0;
            if (menu->queued_dir != 0) {
                func_0207b49c(menu_va, menu->queued_dir);
                menu->queued_dir = 0;
            }
        } else if (s < 0) {
            menu->scroll += SCROLL_STEP;
        } else {
            menu->scroll -= SCROLL_STEP;
        }
    }
    for (i = 0; i < NUM_ARROWS; i++) {
        if (menu->timers[i] != 0) {
            if (--menu->timers[i] == 0) {
                func_0207b5dc(menu_va, i, 0);
            }
        }
    }
    func_0207b540(menu_va);
    ds_stack_restore(mark);
}
