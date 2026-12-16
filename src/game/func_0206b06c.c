/* Converted from lsw2-cpp (func_0206b06c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0206b06c (888 bytes). */
typedef struct S_0206b06c_Data {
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
    u16 f2c;} S_0206b06c_Data;

typedef struct {
    ds_ptr vtbl;
    u8 pad[4];
    u16 f8;} S_0206b06c_Obj;

typedef struct {
    u8 pad[8];
    u16 f8;} S_0206b06c_Flag;

typedef struct {
    u8 pad[0x20];
    u32 f20;
    ds_ptr p24;} S_0206b06c_Owner;

typedef struct {
    u8 pad0;
    u8 b;
    u16 s;
    u8 pad4[8];} S_0206b06c_Elem;

typedef struct {
    u8 pad00[0x4];
    ds_ptr p04;
    u8 pad08[0x8];
    ds_ptr p10;
    ds_ptr p14;
    u32 f18;
    u8 pad1c[0x4];
    u32 f20;
    u32 f24;
    S_0206b06c_Elem arr[8];} S_0206b06c_Self;

void func_0206b06c(ds_ptr self_va) {
    S_0206b06c_Self *self = (self_va != 0u) ? DS_PTR(S_0206b06c_Self, self_va) : NULL;
    ds_ptr loc_mark = ds_stack_mark();
    ds_ptr loc_va = ds_stack_alloc(4);
    u16 *loc = DS_PTR(u16, loc_va);

    if (self->p14 != 0) {
        /* ARM offset 0x20: vtable load [obj,#0], slot byte offset 8. */
        DS_VCALL(self->p14, 0x8u, void (*)(ds_ptr), self->p14);
        if (!(DS_FIELD_R(u16, self->p14, 8) & 1)) {
            ds_stack_restore(loc_mark);
            return;
        }
        if (self->p14 != 0) {
            /* ARM offset 0x48: vtable load [obj,#0], slot byte offset 4. */
            DS_VCALL(self->p14, 0x4u, void (*)(ds_ptr), self->p14);
        }
        self->p14 = 0;
        func_0205365c(self->p10, 0);
        func_0206b3e4(self_va, 1);
        ds_stack_restore(loc_mark);
        return;
    }

    {
        s32 flag = 0;
        u32 i;
        loc[0] = 0;
        loc[1] = 0;
        if (DS_GLOBAL(struct S_0206b06c_Data, data_021044a4).b2) {
            loc[0] = DS_GLOBAL(struct S_0206b06c_Data, data_021044a4).f2a;
            loc[1] = DS_GLOBAL(struct S_0206b06c_Data, data_021044a4).f2c;
        }
        for (i = 0; i < self->f24; i++) {
            if (func_02064a58(ds_host_to_va(&self->arr[i]), loc_va) == 0) {
                continue;
            }
            if ((self->f18 == i && self->arr[i].b != 0) || (s32) self->arr[i].s >= 10) {
                func_0206b5c4(self_va);
            } else if (self->f18 != i && self->arr[i].b != 0) {
                self->f18 = i;
                game_audio_play_sfx(0xb6, 0);
                func_0206b3e4(self_va, 0);
                self->f20 = 0;
            }
            flag = 1;
            break;
        }
        if (flag != 0) {
            ds_stack_restore(loc_mark);
            return;
        }
        if (func_0205cfe8(DS_ADDR(data_021027f8), ds_host_to_va(&self->f18), 0, self->f24, 4)) {
            game_audio_play_sfx(0xb6, 0);
            func_0206b3e4(self_va, 0);
            self->f20 = 0;
            ds_stack_restore(loc_mark);
            return;
        }
        if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 1, 4)) {
            func_0206b5c4(self_va);
            self->f20 = 0;
            ds_stack_restore(loc_mark);
            return;
        }
        if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 2, 4)) {
            game_audio_play_sfx(0xb5, 0);
            DS_PTR(S_0206b06c_Flag, DS_PTR(S_0206b06c_Owner, self->p04)->p24)->f8 |= 1;
            DS_PTR(S_0206b06c_Owner, self->p04)->f20 |= 4;
            ds_stack_restore(loc_mark);
            return;
        }
        if (self->f18 <= 1) {
            if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x330, 4)) {
                s32 a = 1;
                s32 b = 0;
                if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x10, 4)) {
                    a = b;
                } else if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x100, 4)) {
                    a = b;
                    b = 1;
                } else if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x200, 4)) {
                    b = a;
                }
                if (func_0206b628(self_va, a, b) == 0) {
                    ds_stack_restore(loc_mark);
                    return;
                }
                func_0206b3e4(self_va, 0);
                ds_stack_restore(loc_mark);
                return;
            } else if (game_input_is_held(DS_ADDR(data_021027f8), 0x30, 4)) {
                if (self->f20 < 10) {
                    self->f20 = self->f20 + 1;
                    ds_stack_restore(loc_mark);
                    return;
                }
                if (func_0206b628(self_va, game_input_is_held(DS_ADDR(data_021027f8), 0x20, 4), 0) == 0) {
                    ds_stack_restore(loc_mark);
                    return;
                }
                func_0206b3e4(self_va, 0);
                ds_stack_restore(loc_mark);
                return;
            } else {
                self->f20 = 0;
            }
        } else {
            self->f20 = 0;
        }
    }
    ds_stack_restore(loc_mark);
}
