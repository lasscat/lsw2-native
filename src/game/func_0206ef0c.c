/* Converted from lsw2-cpp (func_0206ef0c) for lsw2-native (32-bit NDS Virtual Arena). */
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
    u16 f2a;
    u16 f2c;} Data;

typedef struct {
    u8 pad00[0x66];
    u16 f66;} Pad;

typedef struct {
    ds_ptr vt;} Iface;

typedef struct {
    u8 pad00[0x90];
    u8 f90;
    u8 f91;
    u16 f92;} Menu;

typedef struct {
    u8 pad00[0x28];
    s32 f28;
    u8 pad2c[0x84 - 0x2c];
    s32 f84;} Ctx;

static inline s32 between(s32 v, u32 lo, s32 hi) {
    return v >= lo && v < hi;
}
static inline s32 in_a(u32 x, u32 y) {
    return between(x, 0x24, 0x64) && y >= 0x70 && (s32) y < 0x90;
}

void func_0206ef0c(ds_ptr arg0) {
    Menu *m = DS_PTR(Menu, arg0);
    ds_ptr vobj;
    u32 y, old, x;
    x   = 0;
    y   = 0;
    old = m->f90;

    vobj = DS_GLOBAL(ds_ptr, data_021092f4);
    if (DS_FIELD_R(u16,
                   DS_VCALL(vobj, 0x00u, ds_ptr (*)(ds_ptr, s32), vobj, 0),
                   0x66) & 4) {
        if (m->f91 == 0 || m->f92 != DS_FIELD_R(u16,
                                               DS_VCALL(vobj, 0x00u, ds_ptr (*)(ds_ptr, s32), vobj, 0),
                                               0x66)) {
            m->f91 = 1;
            func_02072cd0();
            game_state_request_transition(DS_ADDR(data_02102900), 0xf, 0, 0, 0, 0);
            game_state_request_transition(DS_ADDR(data_02102900), 0x26, 1, 0, 0, 0);
            DS_GLOBAL(Ctx, data_02102900).f84             = 1;
            DS_FIELD_W(s32, DS_ADDR(data_02102900), 0x64, 1);
            return;
        }
    }
    if (m->f91 != 0) {
        return;
    }
    m->f92 = DS_FIELD_R(u16,
                        DS_VCALL(vobj, 0x00u, ds_ptr (*)(ds_ptr, s32), vobj, 0),
                        0x66);
    if (DS_GLOBAL(Data, data_021044a4).b4) {
        x = DS_GLOBAL(Data, data_021044a4).f2a & 0xff;
        y = DS_GLOBAL(Data, data_021044a4).f2c & 0xff;
    }
    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x20, 4) != 0 || in_a(x, y)) {
        m->f90 = 1;
        func_0206f200(arg0);
    } else if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x10, 4) != 0 || (x >= 0xa4 && (s32) x < 0xe4 && y >= 0x70 && (s32) y < 0x90)) {
        m->f90 = 2;
        func_0206f200(arg0);
    }
    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 1, 4) == 0) {
        if (m->f90 != old) {
            return;
        }
        if (!in_a(x, y)) {
            if (!(x >= 0xa4 && (s32) x < 0xe4 && y >= 0x70 && (s32) y < 0x90)) {
                return;
            }
        }
    }
    if (m->f90 != 0) {
        DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xbb8), 0xd, m->f90);
        game_state_request_transition(DS_ADDR(data_02102900), DS_FIELD_R(s32, DS_ADDR(data_02102900), 0x28), 1, 0, 0, 0);
    }
}
