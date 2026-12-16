/* Converted from lsw2-cpp (func_0206a1f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0206a1f4 (1844 bytes), C++.
 *
 * Update callback reached through the pointer table data_020fe7fc. It runs
 * the state machine kept in the halfword at +0x84 (states 1, 2, 3, 5, 6, 7;
 * state 7 ends in 9) and then bumps the call counter at +0x14, calling
 * func_020b90b0 once when it reaches 0x21b and func_020b9204 plus
 * func_020b90b0 (last two arguments swapped) when it reaches 0x220.
 *
 * - state 3 polls the value behind model->anim (+0x148 of the object at +0x2c)
 *   against fixed checkpoints, selected by the halfword at +0x86; once the
 *   model pointer is null it sets up the entries at +0x40/+0x50 and goes to 5.
 * - state 5 adds FX_Div(DS_GLOBAL(s32, data_020ff9a4), 0xa000) to the value at +0x30 each call
 *   and hands it to func_02053888 until the value from func_02053af8 reaches
 *   DS_GLOBAL(Fx, data_020ff9a0), where it is clamped and the state moves to 6.
 * - state 7 offsets the positions of the entries at +0x40 and +0x48 by
 *   (DS_GLOBAL(s32, data_020ff9a8), 0x8000) each call; once the +0x40 y value reaches 0xa0000
 *   it is pinned there, the object at +0x28 is released through its second
 *   virtual slot (vtable +4) and cleared, and DS_ADDR(data_02102900) is reconfigured.
 *
 * C++ evidence: `ldr r1, [r0]; ldr r1, [r1, #4]; blx r1` with this in r0 is
 * a virtual call; the unfolded `add rX, sp, #n; ldr rY, [rX, #k]` reads come
 * from inline members called on by-value Fx/Vec2 temporaries.
 */
typedef struct HalfWord {
    u16 v;
} HalfWord;

typedef struct ShortPair {
    s16 a;
    s16 b;
} ShortPair;

typedef struct Obj {
    u8 pad0[0x14];
    s32 timer;
    u8 pad18[0x10];
    ds_ptr actor;
    ds_ptr model;
    s32 f30;
    u8 pad34[4];
    s32 f38[2];
    s32 f40[2];
    s32 f48[2];
    u8 f50[0x30];
    u8 f80;
    u8 f81;
    u8 pad82[2];
    u16 state;
    u16 mode;
    ds_ptr f88;
    ds_ptr f8c;
} Obj;

typedef struct Flags8 {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
} Flags8;

/* 8-byte .rodata table of halfwords (src/data/main_rodata_020ede9c.c);
 * the array form lets the element load be scheduled before the state store. */

static inline s32 modelAnim(ds_ptr model_va) {
    ds_ptr anim_va = DS_FIELD_R(ds_ptr, model_va, 0x148u);
    if (anim_va != 0u) {
        return DS_FIELD_R(s32, anim_va, 0u);
    }
    return 0;
}

void func_0206a1f4(ds_ptr o_va) {
    Obj *o = DS_PTR(Obj, o_va);

    switch (o->state) {
        case 1:
            if (func_0206aad4(o_va) == 0) {
                break;
            }
            func_0205365c(o_va + 0x38u, 0);
            o->state = 2;
            o->f81 = 0;
            func_02063a90(1, 0);
            break;
        case 2:
            if (o->f80 == 0) {
                func_02065a78(o_va + 0x50u, 1, 0x80, 0x10, 0xf8, game_text_decode_string(0), 1);
                o->f80 = 1;
            } else if (DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, o->actor, 0x160u), 0u) == 0x1d000) {
                func_0206a96c(o_va);
                o->state = 3;
            }
            break;
        case 3:
            if (o->model != 0u) {
                if (o->mode == 3 && modelAnim(o->model) == 0x6a000) {
                    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
                    DS_FIELD_R(u32, o->actor, 8u) &= ~1u;
                    func_0206d6cc(o->f88);
                    func_0206d7fc(o->f88, 1);
                    func_02063ae0(1, 0);
                } else if (o->mode == 3 && modelAnim(o->model) == 0x7a000) {
                    func_0206ab54(o_va);
                }
                if (o->mode == 2 && modelAnim(o->model) == 0x78000) {
                    func_02063ae0(1, 0);
                } else if (o->mode == 2 && modelAnim(o->model) == 0x8c000) {
                    MI_DmaFill16(3u, (ds_ptr)func_02053b14(o_va + 0x38u), 0u, 0x800u);
                    func_02065a78(o_va + 0x50u, 1, 0x80, 0x59, 0xf8, game_text_decode_string(1), 1);
                    func_02063a90(1, 0);
                }
                if ((DS_FIELD_R(u16, o->model, 0x14eu) & 0x2u) != 0u) {
                    func_0206a96c(o_va);
                }
            }
            if (o->model == 0u) {
                ds_ptr sp_mark = ds_stack_mark();
                ds_ptr out_va = ds_stack_alloc(8u);
                ds_ptr pair_va = ds_stack_alloc(sizeof(ShortPair));
                ShortPair *pair = DS_PTR(ShortPair, pair_va);
                pair->a = 0;
                pair->b = 0x18;
                o->state = 5;
                func_020534f4(o_va + 0x40u, 0, 1, DS_FIELD_R(u16, DS_ADDR(data_020ede9c), 4u));
                func_0205365c(o_va + 0x40u, 0);
                func_02054c80(out_va, o_va + 0x40u, 0x1399u, 0u, 1u, 0x20u, 0x20u, 0xe0u, pair_va, 0);
                ds_stack_restore(sp_mark);
                func_02065658(o_va + 0x50u, o_va + 0x40u);
                func_02065600(o_va + 0x50u, 4);
                func_0206574c(o_va + 0x50u, 0, -1);
                func_02065a78(o_va + 0x50u, 0x2d0, 0x80, 0x5a, 0xf0, game_text_decode_string(0x2aa), 1);
                func_02065658(o_va + 0x50u, o_va + 0x38u);
                func_020536a8(o_va + 0x48u, 1);
                func_020b90e4(0u, 0xffu);
            }
            break;
        case 5: {
            ds_ptr sp_mark = ds_stack_mark();
            ds_ptr fx_va = ds_stack_alloc(4u);
            s32 fx_val;
            o->f30 += FX_Div(DS_GLOBAL(s32, data_020ff9a4), 0xa000);
            func_02053af8(fx_va, (s32)(o_va + 0x48u));
            fx_val = *DS_PTR(s32, fx_va);
            ds_stack_restore(sp_mark);
            if (fx_val < DS_GLOBAL(s32, data_020ff9a0)) {
                func_02053888(o_va + 0x48u, (u32)o->f30);
            } else {
                o->f30 = DS_GLOBAL(s32, data_020ff9a0);
                func_02053888(o_va + 0x48u, (u32)o->f30);
                func_02065600(o_va + 0x50u, 4);
                func_0206574c(o_va + 0x50u, 6, -2);
                func_02065a78(o_va + 0x50u, 0x2bc, 0x80, 0x8c, 0xf0, game_text_decode_string(8), 1);
                o->state = 6;
            }
            break;
        }
        case 6:
            if (!(DS_GLOBAL(u8, data_021044a4) & 0x10u) && game_input_is_just_pressed((s32)DS_ADDR(data_021027f8), 0x2f0f, 4) == 0) {
                break;
            }
            func_020660c0(o_va + 0x50u, 0, 0x11, 0xc0, 0u);
            o->state = 7;
            break;
        case 7: {
            ds_ptr sp_mark = ds_stack_mark();
            ds_ptr v_va = ds_stack_alloc(8u);
            ds_ptr dst_va = ds_stack_alloc(8u);
            s32 *v = DS_PTR(s32, v_va);
            s32 *dst = DS_PTR(s32, dst_va);

            func_02053aac(v_va, (s32)(o_va + 0x40u));
            dst[0] = v[0] + DS_GLOBAL(s32, data_020ff9a8);
            dst[1] = v[1] + 0x8000;
            func_020536ec((s32)(o_va + 0x40u), dst_va);

            func_02053aac(v_va, (s32)(o_va + 0x48u));
            dst[0] = v[0] + DS_GLOBAL(s32, data_020ff9a8);
            dst[1] = v[1] + 0x8000;
            func_020536ec((s32)(o_va + 0x48u), dst_va);

            func_02053aac(v_va, (s32)(o_va + 0x40u));
            if (v[1] < 0xa0000) {
                ds_stack_restore(sp_mark);
                break;
            }
            dst[0] = 0;
            dst[1] = 0xa0000;
            func_020536ec((s32)(o_va + 0x40u), dst_va);
            ds_stack_restore(sp_mark);

            o->state = 9;
            if (o->actor != 0u) {
                DS_VCALL(o->actor, 0x04u, void (*)(ds_ptr), o->actor);
            }
            o->actor = 0u;
            game_state_request_transition((s32)DS_ADDR(data_02102900), 0x11, 0, 4, 0, 0);
            game_state_request_transition((s32)DS_ADDR(data_02102900), 0xf, 1, 0, 0, 0);
            DS_FIELD_W(ds_ptr, DS_ADDR(data_02102900), 0x50u, o->f88);
            DS_FIELD_W(ds_ptr, DS_ADDR(data_02102900), 0x54u, o->f8c);
            DS_FIELD_W(s32, DS_ADDR(data_02102900), 0x64u, 1);
            DS_FIELD_W(s32, DS_ADDR(data_02102900), 0x84u, 1);
            break;
        }
    }

    o->timer++;
    if (o->timer == 0x21b) {
        func_020b90b0(0, (s32)DS_FIELD_R(u8, DS_ADDR(data_02104364), 10u), 0, 0x14);
    } else if (o->timer == 0x220) {
        func_020b9204();
        func_020b90b0(0, 0, (s32)DS_FIELD_R(u8, DS_ADDR(data_02104364), 10u), 0x14);
    }
}
