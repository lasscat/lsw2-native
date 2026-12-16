/* Converted from lsw2-cpp (func_02099344) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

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
    s16 y;} Touch;

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;} Rect;

typedef struct {
    u8 pad[6];
    Rect rects[3];} RectTable;

typedef struct {
    u8 pad[0x2A];
    u8 cur;} Pad;

typedef struct Slot {
    u8 pad0[8];
    u16 level;
    u8 pad1[0x40 - 0xA];} Slot;

typedef struct Table {
    u8 pad[0x2240];
    struct Slot slot[4];} Table;

typedef struct {
    u8 pad[0x4C8];
    s32 frame;} Clock;

/* Byte offsets from self_va (self+0x2000 base used by the ARM window). */
enum {
    OFF_B00 = 0x2b00,
    OFF_B01 = 0x2b01,
    OFF_B02 = 0x2b02,
    OFF_B04 = 0x2b04,
    OFF_B06 = 0x2b06,
    OFF_B07 = 0x2b07,
    OFF_B10 = 0x2b10,
    OFF_B14 = 0x2b14,
    OFF_B18 = 0x2b18,
    OFF_B1C = 0x2b1c,
    OFF_A98 = 0x2a98,
    OFF_ACC = 0x2acc
};

enum {
    RECT_COUNT = 3,
    CHOICE_COUNT = 10,
    COUNTDOWN_LIMIT = 30
};

void func_02099344(ds_ptr self_va) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr msg_va = ds_stack_alloc(0x1c);
    ds_ptr msg2_va = ds_stack_alloc(0x1c);
    ds_ptr seed_va = ds_stack_alloc(0x1c);
    ds_ptr p;
    ds_ptr iface;
    s64 now;
    u8 i;
    u8 sel;
    s8 cur;
    s32 dir;
    u32 choice;

    if (DS_FIELD_R(ds_ptr, self_va, OFF_B1C) == 0u) {
        if (DS_GLOBAL(s32, data_027e02a4) == 0) {
            DS_GLOBAL(s32, data_027e02a4) = 1;
        } else {
            DS_GLOBAL(s32, data_027e02a4) = 0;
        }
        p = func_02093154((s32) DS_ADDR(data_0210930c),
                          (s32) DS_FIELD_R(s8, self_va, OFF_B07) + 0x32);
        DS_FIELD_W(ds_ptr, self_va, OFF_B1C, p);
        if (p != 0u) {
            game_camera_set_target(game_camera_get(), p);
            func_020a1664(game_camera_get());
        }
        if (DS_GLOBAL(s32, data_027e02a4) == 0) {
            DS_GLOBAL(s32, data_027e02a4) = 1;
        } else {
            DS_GLOBAL(s32, data_027e02a4) = 0;
        }
    }
    iface = DS_FIELD_R(ds_ptr, DS_ADDR(data_021092f4), 0);
    if (DS_VCALL(iface, 0x1cu, s32 (*)(ds_ptr), iface) != 0 &&
        DS_FIELD_R(u8, self_va, OFF_B01) == 0) {
        func_020b04f0(DS_ADDR(data_0210794c), 4, (ds_ptr) 0, 0xFF);
        DS_FIELD_W(u8, self_va, OFF_B01, 1);
    }

    /* sel stays RECT_COUNT when no rect contains the touch point. */
    sel = RECT_COUNT;
    if (DS_GLOBAL(Touch, data_021044a4).b4) {
        for (i = 0; i < RECT_COUNT; i++) {
            Rect *rects = DS_GLOBAL(RectTable, data_020f76c4).rects;
            u16 y = (u16) (s16) (s32) DS_GLOBAL(Touch, data_021044a4).y;
            u16 x = (u16) (s16) (s32) DS_GLOBAL(Touch, data_021044a4).x;
            u16 h = rects[i].h;
            u16 w = rects[i].w;
            u16 ry = rects[i].y;
            u16 rx = rects[i].x;
            if (x >= rx && x < rx + w && y >= ry && y < ry + h) {
                sel = i;
                break;
            }
        }
    }

    if (DS_FIELD_R(u8, self_va, OFF_B01) != 0 &&
        DS_FIELD_R(u8, self_va, OFF_B14 + (u32) DS_GLOBAL(Pad, data_021027f8).cur) == 0) {
        cur = DS_FIELD_R(s8, self_va, OFF_B07);
        dir = 0;
        if (game_input_is_just_pressed((s32) DS_ADDR(data_021027f8), 0x20,
                          (s32) DS_GLOBAL(Pad, data_021027f8).cur) != 0 || sel == 0) {
            dir = -1;
            do {
                cur--;
                if (cur < 0) {
                    cur = CHOICE_COUNT - 1;
                }
                choice = (u32) cur;
            } while (game_save_is_character_unlocked((s32) DS_ADDR(data_02104d90),
                                   (s32) *DS_PTR(u32, (ds_ptr) DS_ADDR(data_020ffa00) +
                                                      (choice << 2))) == 0);
        } else if (game_input_is_just_pressed((s32) DS_ADDR(data_021027f8), 0x10,
                                 (s32) DS_GLOBAL(Pad, data_021027f8).cur) != 0 || sel == 1) {
            dir = 1;
            do {
                cur++;
                if (cur >= CHOICE_COUNT) {
                    cur = 0;
                }
                choice = (u32) cur;
            } while (game_save_is_character_unlocked((s32) DS_ADDR(data_02104d90),
                                   (s32) *DS_PTR(u32, (ds_ptr) DS_ADDR(data_020ffa00) +
                                                      (choice << 2))) == 0);
        }
        if (dir != 0) {
            DS_FIELD_W(s8, self_va, OFF_B07, cur);
            if (DS_GLOBAL(s32, data_027e02a4) == 0) {
                DS_GLOBAL(s32, data_027e02a4) = 1;
            } else {
                DS_GLOBAL(s32, data_027e02a4) = 0;
            }
            p = func_02093154((s32) DS_ADDR(data_0210930c),
                              (s32) DS_FIELD_R(s8, self_va, OFF_B07) + 0x32);
            if (p != 0u) {
                game_camera_set_target(game_camera_get(), p);
            }
            func_020a15b8(game_camera_get(), (s8) dir);
            if (DS_GLOBAL(s32, data_027e02a4) == 0) {
                DS_GLOBAL(s32, data_027e02a4) = 1;
            } else {
                DS_GLOBAL(s32, data_027e02a4) = 0;
            }
            func_02099914(self_va);
        }

        now = DS_GLOBAL(Clock, data_02108d90).frame;
        if (now - DS_FIELD_R(s32, self_va, OFF_B18) >= COUNTDOWN_LIMIT) {
            DS_FIELD_W(s8, self_va, OFF_B07, 0);
            if (DS_GLOBAL(s32, data_027e02a4) == 0) {
                DS_GLOBAL(s32, data_027e02a4) = 1;
            } else {
                DS_GLOBAL(s32, data_027e02a4) = 0;
            }
            p = func_02093154((s32) DS_ADDR(data_0210930c),
                              (s32) DS_FIELD_R(s8, self_va, OFF_B07) + 0x32);
            if (p != 0u) {
                game_camera_set_target(game_camera_get(), p);
            }
            if (DS_GLOBAL(s32, data_027e02a4) == 0) {
                DS_GLOBAL(s32, data_027e02a4) = 1;
            } else {
                DS_GLOBAL(s32, data_027e02a4) = 0;
            }
            func_02099914(self_va);
            DS_FIELD_W(u8, msg_va, 0, DS_GLOBAL(Pad, data_021027f8).cur);
            DS_FIELD_W(u8, msg_va, 1, (u8) DS_FIELD_R(s8, self_va, OFF_B07));
            func_020b04f0(DS_ADDR(data_0210794c), 9, msg_va, 0xFF);
            DS_FIELD_W(u8, self_va,
                       OFF_B14 + (u32) DS_GLOBAL(Pad, data_021027f8).cur, 1);
            func_02099914(self_va);
        } else {
            func_02053c2c((s32) (self_va + (u32) OFF_A98), 0, 9, 0x20, 3, 0);
            func_0206574c(self_va + (u32) OFF_ACC, 6, -2);
            func_020661b4((s32) (self_va + (u32) OFF_ACC),
                          (s32) (COUNTDOWN_LIMIT - (now - DS_FIELD_R(s32, self_va, OFF_B18))));
            func_02065be8(self_va + (u32) OFF_ACC, 1, 0x80, 0x48,
                          game_text_decode_string(0x296), 1);
        }
    }

    if ((game_input_is_just_pressed((s32) DS_ADDR(data_021027f8), 1,
                        (s32) DS_GLOBAL(Pad, data_021027f8).cur) != 0 || sel == 2) &&
        DS_FIELD_R(u8, self_va,
                   OFF_B14 + (u32) DS_GLOBAL(Pad, data_021027f8).cur) == 0) {
        DS_FIELD_W(u8, msg2_va, 0, DS_GLOBAL(Pad, data_021027f8).cur);
        DS_FIELD_W(u8, msg2_va, 1, (u8) DS_FIELD_R(s8, self_va, OFF_B07));
        func_020b04f0(DS_ADDR(data_0210794c), 9, msg2_va, 0xFF);
        func_02099914(self_va);
    }

    iface = DS_FIELD_R(ds_ptr, DS_ADDR(data_021092f4), 0);
    if (DS_VCALL(iface, 0x1cu, s32 (*)(ds_ptr), iface) != 0 ||
        DS_FIELD_R(u8, self_va, OFF_B00) != 0) {
        ds_stack_restore(mark);
        return;
    }
    if (DS_FIELD_R(u8, self_va, OFF_B01) == 0) {
        ds_stack_restore(mark);
        return;
    }
    if (DS_FIELD_R(u8, self_va, OFF_B06) < func_02073034()) {
        ds_stack_restore(mark);
        return;
    }
    if (DS_FIELD_R(u8, self_va, OFF_B02) != 0) {
        ds_stack_restore(mark);
        return;
    }
    for (i = 0; i < func_02073034(); i++) {
        s8 bidx = DS_FIELD_R(s8, self_va, OFF_B10 + (u32) i);
        u32 val = *DS_PTR(u32, (ds_ptr) DS_ADDR(data_020ffa00) +
                               ((u32) (bidx & 0xff) << 2));
        DS_GLOBAL(struct Table, data_02104d90).slot[i].level = (u16) val;
    }
    DS_FIELD_W(u16, seed_va, 4, (u16) func_02062ae4(5000));
    DS_FIELD_W(u16, self_va, OFF_B04, DS_FIELD_R(u16, seed_va, 4));
    DS_FIELD_W(s32, seed_va, 0, DS_GLOBAL(s32, data_02101ad4) + 1);
    func_020b04f0(DS_ADDR(data_0210794c), 3, seed_va, 0xFF);
    DS_FIELD_W(u8, self_va, OFF_B00, 1);
    DS_FIELD_W(u8, self_va, OFF_B02, 1);
    ds_stack_restore(mark);
}
