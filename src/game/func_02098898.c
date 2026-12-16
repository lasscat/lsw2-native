/* Converted from lsw2-cpp (func_02098898) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_02098898 - initialiser for a screen/menu object: sets up its
 * sub-objects (sprite at +0x2A98, part at +0x2ACC, object at +0x2AA0), runs
 * func_02098bd4/func_02099914 on it, clears the per-slot byte arrays at
 * +0x2B10/+0x2B14, builds two text objects via func_0201ad50 and finally
 * flags the four entries of the table at data_0210930c + 0x4C. Field roles
 * beyond that are not proven, so names stay positional. */

enum {
    TEXT_SIZE_VAL  = 0x27000,
    TEXT_A_POS_VAL = 0x10000,
    TEXT_B_POS_VAL = 0xD7000,
    ENT_FLAG_SET   = 0x800000,
    ENT_FLAG_CLEAR = 1,
};

typedef struct {
    u16 v;} HalfWord;

typedef struct {
    s32 v;} UnkVal;

typedef struct Obj {
    u8 pad0[0x28];
    s32 f28;
    u8 pad2c[0x2A98 - 0x2C];
    u8 a98[8];
    u8 aa0[0x2C];
    u8 acc[0x36];
    u8 b02;
    u8 pad_b03[3];
    u8 b06;
    s8 b07;
    u8 b08[4];
    u8 b0c[4];
    u8 b10[4];
    u8 b14[4];
    ds_ptr b18;
    ds_ptr b1c;} Obj;

typedef struct Ent {
    u8 pad[8];
    u32 flags;} Ent;

void func_02098898(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    u8 i;
    UnkVal uv, sz, uv2, sz2;
    ds_ptr ent_va;
    Ent *e;

    *DS_PTR(u8, game_camera_get() + 0x25cu) = 1;
    func_02053ee8(DS_ADDR(data_02101b98), 0, 0);
    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    func_0206d6cc(self_va + 0x2aa0u);
    func_0206d7fc(self_va + 0x2aa0u, 1);
    func_020534f4(self_va + 0x2a98u, 1, 0, *DS_PTR(u16, DS_ADDR(data_020f76bc)));
    func_0205365c(self_va + 0x2a98u, 0);
    func_02065600(self_va + 0x2accu, 4);
    func_02065658(self_va + 0x2accu, self_va + 0x2a98u);
    func_0206574c(self_va + 0x2accu, 3, -1);
    func_0206653c(1, 6, 1, 4, 3, 5, 0);
    func_0206574c(self_va + 0x2accu, 0, -2);
    func_02098bd4(self_va);
    func_02072f30(DS_GLOBAL(s32, data_027e02a4), 0xEE, 4, 0);
    self->f28 = 0;
    self->b07 = 0;
    if (DS_GLOBAL(s32, data_027e02a4) == 0) {
        DS_GLOBAL(s32, data_027e02a4) = 1;
    } else {
        DS_GLOBAL(s32, data_027e02a4) = 0;
    }
    func_020a99bc(game_camera_get(), 6);
    self->b1c = func_02093154((s32) DS_ADDR(data_0210930c), self->b07 + 0x32);
    if (self->b1c != 0) {
        game_camera_set_target(game_camera_get(), self->b1c);
    }
    if (DS_GLOBAL(s32, data_027e02a4) == 0) {
        DS_GLOBAL(s32, data_027e02a4) = 1;
    } else {
        DS_GLOBAL(s32, data_027e02a4) = 0;
    }
    for (i = 0; i < 4; i++) {
        self->b14[i] = 0;
        self->b10[i] = 0;
    }
    func_02099914(self_va);
    sz.v = TEXT_SIZE_VAL;
    uv.v = TEXT_A_POS_VAL;
    func_0201ad50(self_va + 0x2b08u, 1, DS_ADDR(data_020f76c4), uv.v, sz.v, 0,
                  (ds_ptr) DS_GLOBAL(s32, data_027e02a4));
    sz2.v = TEXT_SIZE_VAL;
    uv2.v = TEXT_B_POS_VAL;
    /* Literal at ARM +0x2bc is data_020f76bc + 2 (u16 index 1, lsl #1). */
    func_0201ad50(self_va + 0x2b0cu, 1, DS_ADDR(data_020f76bc) + 2u, uv2.v, sz2.v, 0,
                  (ds_ptr) DS_GLOBAL(s32, data_027e02a4));
    self->b06 = 0;
    self->b02 = 0;
    self->b18 = *DS_PTR(ds_ptr, DS_ADDR(data_02108d90) + 0x4c8u);
    for (i = 0; i < 4; i++) {
        /* ARM: add r2, r3, r4, lsl #2 -> ents[] base + i*4 (ds_ptr stride). */
        ent_va = *DS_PTR(ds_ptr, DS_ADDR(data_0210930c) + 0x4cu + (u32) i * 4u);
        if (ent_va != 0u) {
            e = DS_PTR(Ent, ent_va);
            e->flags |= ENT_FLAG_SET;
            /* ARM reloads the same ents[i] slot (lsl #2) before the AND. */
            ent_va = *DS_PTR(ds_ptr, DS_ADDR(data_0210930c) + 0x4cu + (u32) i * 4u);
            e = DS_PTR(Ent, ent_va);
            e->flags &= ~ENT_FLAG_CLEAR;
        }
    }
}
