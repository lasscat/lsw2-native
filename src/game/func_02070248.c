/* Converted from lsw2-cpp (func_02070248) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct OSBirthday {
    u8 month;
    u8 day;
} OSBirthday;

typedef struct OSOwnerInfo {
    u8 language;
    u8 favoriteColour;
    OSBirthday birthday;
    u16 nickName[10];
    u16 nickNameLength;
    u16 comment[26];
    u16 commentLength;
} OSOwnerInfo;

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
    s16 x;
    s16 y;
} Touch;

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

typedef struct {
    s16 x;
    s16 y;
} Pos;

typedef struct {
    u8 pad00[0x48];
    u16 flags;
    u8 pad4a[6];
    u16 name[56];
    s32 used;
} Slot;

typedef struct Menu {
    ds_ptr vptr;
    u8 pad04[0x24];
    u8 bg[0x34];
    u8 text[0x30];
    s32 state;
    s32 done;
    s32 sel;
    u8 prev;
    u8 pad99[3];
    s32 title;
    s32 labels;
} Menu;

static inline s32 hit_rect(s32 x, s32 y, const Rect *r) {
    return x >= r->x && x < r->x + r->w && y >= r->y && y < r->y + r->h;
}

void func_02070248(ds_ptr self_va) {
    Menu *self = (self_va != 0u) ? DS_PTR(Menu, self_va) : NULL;
    const Rect *rects = DS_PTR(Rect, DS_ADDR(data_020edf02));
    const Pos *positions = DS_PTR(Pos, DS_ADDR(data_020edef2));
    u16 *menu_counts = DS_PTR(u16, DS_ADDR(data_02104d2c));
    ds_ptr mark = ds_stack_mark();
    ds_ptr buf_va = ds_stack_alloc(24u);
    ds_ptr info_va = ds_stack_alloc((u32)sizeof(OSOwnerInfo));
    ds_ptr mgr_va;
    ds_ptr slots_va;
    u16 count;
    s32 tx = 0;
    s32 ty = 0;
    s32 y;
    s32 x;
    s32 i;
    s32 j;

    i = 0;
    self->prev = (u8)(self->sel != 0);
    ds_memset(buf_va, 0, 24u);
    OS_GetOwnerInfo(info_va);
    func_020709d4(self_va);
    mgr_va = DS_GLOBAL(ds_ptr, data_0210b348);
    count = (u16)DS_VCALL(mgr_va, 0x5cu, s32 (*)(ds_ptr), mgr_va);
    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x80, 4) != 0) {
        if (++self->sel == (s32)count) {
            func_0206574c(self_va + 0x5cu, 3, -2);
            func_02065be8(self_va + 0x5cu, self->title, 0x80, 0x98, game_text_decode_string(0x69), 1);
        }
    } else if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x40, 4) != 0) {
        if (--self->sel < 0) {
            self->sel = 0;
        }
        if ((s32)self->prev == (s32)count) {
            func_0206574c(self_va + 0x5cu, 0, -2);
            func_02065be8(self_va + 0x5cu, self->title, 0x80, 0x98, game_text_decode_string(0x69), 1);
        }
    }
    if (DS_GLOBAL(Touch, data_021044a4).b4) {
        tx = DS_GLOBAL(Touch, data_021044a4).x;
        ty = DS_GLOBAL(Touch, data_021044a4).y;
    }
    if (self->sel >= (s32)count) {
        self->sel = (s32)count;
    }
    if (count != 0u) {
        slots_va = DS_VCALL(mgr_va, 0x58u, ds_ptr (*)(ds_ptr), mgr_va);
        j = 0;
        while (j < 16 && i < 4) {
            ds_ptr slot_va = slots_va + (u32)j * 0xc4u;
            const Slot *slot = DS_PTR(Slot, slot_va);
            if (slot->used == 0) {
                j++;
                continue;
            }
            if ((slot->flags & 3u) == 2u) {
                j++;
                continue;
            }
            if ((hit_rect(tx, ty, &rects[i]) && self->sel == j) ||
                (game_input_is_just_pressed(DS_ADDR(data_021027f8), 1, 4) != 0 && self->sel == j)) {
                DS_VCALL(mgr_va, 0x44u, void (*)(ds_ptr), mgr_va);
                if (DS_VCALL(mgr_va, 0x10u, s32 (*)(ds_ptr, s32, ds_ptr, s32), mgr_va, 5, slot_va, 1) != 0) {
                    self->state = 9;
                    ds_stack_restore(mark);
                    return;
                }
                self->done = 1;
                func_0207086c(self_va);
                self->state = 14;
                DS_VCALL(self_va, 0x0cu, void (*)(ds_ptr), self_va);
                ds_stack_restore(mark);
                return;
            }
            if (tx >= rects[i].x && tx < rects[i].x + rects[i].w &&
                ty >= rects[i].y && ty < rects[i].y + rects[i].h) {
                self->sel = j;
            }
            if (count != menu_counts[2] ||
                ((s32)self->prev != self->sel && ((s32)self->prev == j || self->sel == j))) {
                ds_memset(buf_va, 0, 24u);
                /* Convert the 16-bit slot name into 8-bit characters in buf. */
                func_02066b4c(slot_va + 0x50u, 30, buf_va);
                y = positions[j].y;
                x = positions[j].x;
                func_02053c2c(self_va + 0x28u, (x - 5) / 8, (y - 5) / 8, 9, 3, 0);
                func_02065600(self_va + 0x5cu, 3);
                if (self->sel == j) {
                    func_0206574c(self_va + 0x5cu, 3, -2);
                } else {
                    func_0206574c(self_va + 0x5cu, 0, -2);
                }
                func_02065be8(self_va + 0x5cu, (s32)((u32)self->labels + (u32)j * 0x78u), x, y, (s32)buf_va, 0);
                func_02065600(self_va + 0x5cu, 4);
            }
            i++;
            j++;
        }
        if (count != menu_counts[2]) {
            func_0207094c(self_va, i);
            self->sel = -1;
            menu_counts[2] = count;
        }
    } else if (menu_counts[2] != 0u) {
        menu_counts[2] = 0u;
        func_0207094c(self_va, 0);
    }
    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 2, 4) == 0) {
        if (!(tx >= 0x70 && tx < 0x90 && ty >= 0x90 && ty < 0xa0) &&
            game_input_is_just_pressed(DS_ADDR(data_021027f8), 1, 4) == 0) {
            ds_stack_restore(mark);
            return;
        }
        if (self->sel != (s32)count) {
            ds_stack_restore(mark);
            return;
        }
    }
    self->state = 4;
    func_020707a4(self_va);
    DS_VCALL(self_va, 0x0cu, void (*)(ds_ptr), self_va);
    ds_stack_restore(mark);
}
