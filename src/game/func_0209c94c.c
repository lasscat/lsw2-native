/* Converted from lsw2-cpp (func_0209c94c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;} Rect;

typedef struct {
    HalfWord head;
    Rect rects[4];} MenuLayout;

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
    s16 f2a;
    s16 f2c;} Touch;

void func_0209c94c(ds_ptr self) {
    u8 sel;
    u8 i;

    {
        ds_ptr obj = DS_GLOBAL(ds_ptr, data_021092f4);
        ds_ptr vtbl = DS_FIELD_R(ds_ptr, obj, 0);
        ds_ptr slot = DS_FIELD_R(ds_ptr, vtbl, 0x1C);
        if (DS_ICALL(slot, s32 (*)(ds_ptr), obj) != 0) {
            return;
        }
    }
    if (DS_GLOBAL(Touch, data_021044a4).b4) {
        sel = 4;
        for (i = 0; i < 4; i++) {
            Rect *rects = DS_PTR(Rect, DS_ADDR(data_020f7734) + 2u);
            u16 y       = (u16) (s16) (s32) DS_GLOBAL(Touch, data_021044a4).f2c;
            u16 x       = (u16) (s16) (s32) DS_GLOBAL(Touch, data_021044a4).f2a;
            u16 h       = rects[i].h;
            u16 w       = rects[i].w;
            u16 y0      = rects[i].y;
            u16 x0      = rects[i].x;
            if (x >= x0 && x < x0 + w && y >= y0 && y < y0 + h) {
                sel = i;
                break;
            }
        }
        if (sel == 4) {
            return;
        }
        if (DS_FIELD_R(u8, self, 0x8c) == sel) {
            func_0209cb94(self);
        }
        DS_FIELD_W(u8, self, 0x8c, sel);
        func_0209cadc(self);
        return;
    }
    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x40, 4) != 0) {
        DS_FIELD_R(u8, self, 0x8c) -= 1;
        if (DS_FIELD_R(u8, self, 0x8c) >= 4) {
            DS_FIELD_W(u8, self, 0x8c, 3);
        }
        func_0209cadc(self);
        return;
    }
    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x80, 4) != 0) {
        DS_FIELD_R(u8, self, 0x8c) += 1;
        if (DS_FIELD_R(u8, self, 0x8c) >= 4) {
            DS_FIELD_W(u8, self, 0x8c, 0);
        }
        func_0209cadc(self);
        return;
    }
    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 1, 4) != 0) {
        func_0209cb94(self);
    }
}
