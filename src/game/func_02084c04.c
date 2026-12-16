/* Converted from lsw2-cpp (func_02084c04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    ds_ptr vtable;
    u8 pad04[4];
    u32 flags;
    u8 pad0c[0x40];
    s32 f4c;
    s32 f50;
    u8 pad54[0x44];
    ds_ptr f98;
    s32 f9c;
    s32 fa0;
    u8 fa4;
    u8 fa5;
    u8 fa6;
} Sprite;

typedef struct {
    ds_ptr vtable;
    ds_ptr f04;
    u16 f08;
    ds_ptr f0c;
    ds_ptr f10;
    s32 f14;
    u8 pad18[4];
    s32 f1c;
    s32 f20;
    ds_ptr f24;
    ds_ptr f28;
    ds_ptr f2c;
    u8 f30[0x60];
} Obj;

enum {
    SPRITE_SIZE    = 0xa8,
    OBJ_SLOT_COUNT = 8,
    OBJ_SLOT_SIZE  = 0xc,
    SYS_FLAG_0200  = 0x200
};

#define SPRITE_FLAG_BIT31 0x80000000u

/*
 * Allocates and initialises one 0xa8-byte child object: base init
 * (func_0201c1f8), vtable DS_ADDR(data_020fd198), data pointer at +0x98, the fields
 * +0x9c..+0xa6, then func_02060cd0(p, mode, flag) where flag is 1 only when
 * bit 0x200 of DS_GLOBAL(s32, data_027e02a8) and bit 31 of p->flags are both clear, and
 * finally clearDataAndInstructionCache(p, data). 0 if allocation fails.
 */
static inline ds_ptr sprite_new(ds_ptr data_va, s32 f9c, u32 mode) {
    ds_ptr p_va = func_0205e80c(SPRITE_SIZE, 0, 4);
    u32 flag;
    if (p_va != 0u) {
        Sprite *p = DS_PTR(Sprite, p_va);
        func_0201c1f8(p_va, 1);
        p->vtable = DS_ADDR(data_020fd198);
        p->f98    = data_va;
        p->f9c    = f9c;
        p->fa0    = 0;
        p->fa4    = 1;
        p->fa5    = 0;
        p->fa6    = 0;
        flag      = 0u;
        if (!(DS_GLOBAL(s32, data_027e02a8) & SYS_FLAG_0200) && !(p->flags & SPRITE_FLAG_BIT31)) {
            flag = 1u;
        }
        func_02060cd0(p_va, mode, flag);
        clearDataAndInstructionCache(p_va, data_va);
    }
    return p_va;
}

ds_ptr func_02084c04(ds_ptr self_va, ds_ptr arg1, ds_ptr arg2, ds_ptr arg3) {
    Obj *self = DS_PTR(Obj, self_va);
    ds_ptr p_va;

    self->vtable = DS_ADDR(data_020fe77c);
    self->f04    = arg1;
    self->f08    = 0;
    self->vtable = DS_ADDR(data_020ff3e0);
    self->f0c    = arg2;
    self->f10    = arg3;
    self->f1c    = 0;
    self->f20    = 0;
    func_020e46bc(self_va + 0x30u, OBJ_SLOT_COUNT, OBJ_SLOT_SIZE, DS_ADDR(func_02064a34), DS_ADDR(func_0206afa4));

    p_va                         = sprite_new(DS_ADDR(data_020ee2a0) + 0x22u, 0, 0);
    self->f24                    = p_va;
    DS_PTR(Sprite, self->f24)->fa6 = 1;
    DS_PTR(Sprite, self->f24)->f4c = 0xa8000;
    DS_PTR(Sprite, self->f24)->f50 = 0xb0000;
    func_0201c478(self->f24, -0xf000, -0xf000, 0xf000, 0);

    p_va                         = sprite_new(DS_ADDR(data_020ee2c8), 0, 0);
    self->f28                    = p_va;
    DS_PTR(Sprite, self->f28)->fa6 = 1;
    DS_PTR(Sprite, self->f28)->f4c = 0x58000;
    DS_PTR(Sprite, self->f28)->f50 = 0xa8000;
    func_0201c478(self->f28, -0xf000, 0, 0xf000, 0xf000);

    p_va                         = sprite_new(DS_ADDR(data_020f0240), 1, 1);
    self->f2c                    = p_va;
    DS_PTR(Sprite, self->f2c)->fa6 = 1;
    DS_PTR(Sprite, self->f2c)->f4c = 0xdc000;
    DS_PTR(Sprite, self->f2c)->f50 = 0x9c000;
    func_0201c478(self->f2c, 0, 0, 0x20000, 0x20000);

    func_02065600(self->f0c, 4);
    func_0206574c(self->f0c, 6, 0);
    self->f14 = func_02065be8(self->f0c, 1, 0x80, 8, game_text_decode_string(7), 1);
    func_02065600(self->f0c, 3);
    func_0206574c(self->f0c, 0, 0);
    func_020852c8(self_va);
    return self_va;
}
