/* Converted from lsw2-cpp (func_02084f58) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02084f58 (880 bytes). */
typedef struct S_02084f58_Data {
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
    u16 f2c;} S_02084f58_Data;

typedef struct {
    u8 pad0;
    u8 b;
    u16 s;
    u8 pad4[8];} S_02084f58_Elem;

typedef struct {
    u8 pad0[0x8];
    u32 f8;
    u8 padc[0x88];
    s32 f94;} S_02084f58_Sub;

typedef struct {
    u8 pad[0x20];
    s32 f20;} S_02084f58_Owner;

typedef struct {
    s32 a;
    u8 pad[0x18];} S_02084f58_Tmp;

typedef struct {
    u8 pad00[0x4];
    ds_ptr p04;
    u16 f08;
    u8 pad0a[0x2];
    ds_ptr p0c;
    u8 pad10[0xc];
    s32 f1c;
    s32 f20;
    ds_ptr p24;
    ds_ptr p28;
    ds_ptr p2c;
    S_02084f58_Elem arr[8];} S_02084f58_Self;

void func_02084f58(ds_ptr self_va) {
    S_02084f58_Self *self = DS_PTR(S_02084f58_Self, self_va);
    ds_ptr mark;
    ds_ptr base;
    ds_ptr loc_va;   /* ARM sp+4: two u16 words */
    ds_ptr v_va;     /* ARM sp+8: S_02084f58_Tmp */
    s32 f5  = 0;
    s32 f6  = 0;
    s32 f11 = 0;
    s32 prev = self->f1c;
    u32 i;
    s32 ok;

    /* loc and v are passed to callees as DS addresses (ARM sp slots). */
    mark = ds_stack_mark();
    base = ds_stack_alloc(12u);
    loc_va = (ds_ptr) ((u32) base + 4u);
    v_va   = (ds_ptr) ((u32) base + 8u);

    DS_FIELD_W(u16, loc_va, 0, 0u);
    DS_FIELD_W(u16, loc_va, 2, 0u);
    if (DS_GLOBAL(S_02084f58_Data, data_021044a4).b2) {
        DS_FIELD_W(u16, loc_va, 0,
                   DS_GLOBAL(S_02084f58_Data, data_021044a4).f2a);
        DS_FIELD_W(u16, loc_va, 2,
                   DS_GLOBAL(S_02084f58_Data, data_021044a4).f2c);
    }
    for (i = 0; i < 8; i++) {
        ds_ptr elem_va = (ds_ptr) ((u32) self_va + 0x30u + (u32) i * 0xcu);
        if (func_02064a58(elem_va, loc_va) == 0) {
            continue;
        }
        {
            u32 t = i + (u32) self->f20;
            if ((self->f1c == (s32) t && self->arr[i].b != 0)
                || (s32) self->arr[i].s >= 10) {
                f6 = 1;
            } else if (self->f1c != (s32) t && self->arr[i].b != 0) {
                game_audio_play_sfx(0xb6, 0);
                self->f1c = (s32) t;
                f5        = 1;
            }
        }
        f11 = 1;
        break;
    }
    if (f11 == 0) {
        ok = 1;
        if (DS_FIELD_R(s32, self->p24, 0x94) != 1
            && DS_FIELD_R(s32, self->p28, 0x94) != 1) {
            ok = 0;
        }
        if (ok && DS_GLOBAL(S_02084f58_Data, data_021044a4).b5) {
            if (DS_FIELD_R(s32, self->p24, 0x94) == 1) {
                s32 v = self->f1c - 1;
                if (v < 0) {
                    v = 0x11;
                }
                self->f1c = v;
            } else if (DS_FIELD_R(s32, self->p28, 0x94) == 1) {
                s32 v = self->f1c + 1;
                if (v == 0x12) {
                    v = 0;
                }
                self->f1c = v;
            }
        } else {
            ok = 0;
        }
        if (ok || func_0205cfe8(DS_ADDR(data_021027f8),
                                (u32) self_va + 0x1cu, 0, 0x12, 4)) {
            u32 st = (u32) self->f1c;
            if (st == 0 && prev == 0x11) {
                self->f20 = 0;
            } else if (st == 0x11 && prev == 0) {
                self->f20 = 0xa;
            } else {
                u32 t = (u32) self->f20;
                if (st >= t + 8u) {
                    self->f20 = (s32) (t + 1u);
                } else if (st < t) {
                    self->f20 = (s32) (t - 1u);
                }
            }
            game_audio_play_sfx(0xb6, 0);
            f5 = 1;
        } else {
            if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x30, 4)) {
                f6 = 1;
            } else if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 2, 4)
                || (DS_FIELD_R(s32, self->p2c, 0x94) == 1
                    && DS_GLOBAL(S_02084f58_Data, data_021044a4).b5)) {
                DS_FIELD_W(u32, self->p24, 8,
                           DS_FIELD_R(u32, self->p24, 8) & ~1u);
                DS_FIELD_W(u32, self->p28, 8,
                           DS_FIELD_R(u32, self->p28, 8) & ~1u);
                DS_FIELD_W(u32, self->p2c, 8,
                           DS_FIELD_R(u32, self->p2c, 8) & ~1u);
                game_audio_play_sfx(0xb5, 0);
                self->f08 = (u16) (self->f08 | 1u);
                DS_FIELD_W(s32, self->p04, 0x20,
                           DS_FIELD_R(s32, self->p04, 0x20) | 4);
                func_02065600(self->p0c, 4);
                ds_stack_restore(mark);
                return;
            }
        }
    }
    if (f6) {
        if (func_02086740(DS_ADDR(data_02104d90), self->f1c) != 0) {
            game_audio_play_sfx(0xb4, 0);
            if (DS_GLOBAL(u32, data_027e02a8) & 0x40u) {
                DS_FIELD_W(s32, v_va, 0, self->f1c);
                func_020b04f0(DS_ADDR(data_0210794c), 0x36, v_va, 0xff);
            } else {
                func_02086810(DS_ADDR(data_02104d90), self->f1c, 1);
            }
            f5 = 1;
        } else {
            game_audio_play_sfx(0xb7, 0);
        }
    }
    if (!f5) {
        ds_stack_restore(mark);
        return;
    }
    func_020852c8(self_va);
    ds_stack_restore(mark);
}
