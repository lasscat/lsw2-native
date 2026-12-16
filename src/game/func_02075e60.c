/* Converted from lsw2-cpp (func_02075e60) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 f0 : 2;
    u8 flagB : 1;
    u8 f1 : 1;
    u8 flagA : 1;
    u8 f2 : 3;
    u8 pad2[41];
    u16 v42;
    u16 v44;} Global;

typedef struct Quad {
    s32 a;
    s32 b;
    s32 c;
    s32 d;} Quad;

typedef struct Object {
    ds_ptr vptr;
    u32 pad[2];
    ds_ptr items[4];
    u32 f1c;
    u32 f20;
    u8 f24;} Object;

void func_02075e60(ds_ptr obj_va) {
    Object *obj = (obj_va != 0u) ? DS_PTR(Object, obj_va) : NULL;
    s32 i;
    s32 a;
    s32 b;
    s32 d2;
    s32 d1;
    s32 v;
    s64 p;
    s64 q;
    u32 sum;
    u16 g42;
    s32 hi;
    u16 g44;
    Quad q4;

    for (i = 0; i < 4; i++) {
        game_sprite_set_frame(obj->items[i], 0);
    }
    if (DS_GLOBAL(Global, data_021044a4).flagA) {
        obj->f1c = (u32) DS_GLOBAL(Global, data_021044a4).v42 << 12;
        obj->f20 = (u32) DS_GLOBAL(Global, data_021044a4).v44 << 12;
        a        = 0x7f000 - (s32) obj->f1c;
        b        = 0x54000 - (s32) obj->f20;
        p        = (s64) a * a;
        q        = (s64) b * b;
        sum      = (u32) ((p + 0x800) >> 12) + (u32) ((q + 0x800) >> 12);
        q4.a     = sum;
        q4.b     = sum;
        v        = FX_Sqrt(sum);
        if (v < 0x30000) {
            obj->f24 = 1;
        }
        return;
    } else if (DS_GLOBAL(Global, data_021044a4).flagB) {
        if (obj->f24 == 0) {
            return;
        }
        g44 = DS_GLOBAL(Global, data_021044a4).v44;
        g42 = DS_GLOBAL(Global, data_021044a4).v42;
        hi  = (s32) ((u32) g44 << 12);
        if (hi >= 0x84000) {
            hi = 0x84000;
        } else if (hi <= 0x24000) {
            hi = 0x24000;
        }
        d2 = hi - (s32) obj->f20;
        d1 = ((s32) g42 << 12) - (s32) obj->f1c;
        if (d1 > 0) {
            game_sprite_set_frame(obj->items[3], 1);
        }
        if (d1 < 0) {
            game_sprite_set_frame(obj->items[2], 1);
        }
        if (d2 < 0) {
            game_sprite_set_frame(obj->items[0], 1);
        }
        if (d2 > 0) {
            game_sprite_set_frame(obj->items[1], 1);
        }
        {
            ds_ptr mark  = ds_stack_mark();
            ds_ptr q4_va = ds_stack_alloc((u32) sizeof(Quad));
            Quad *q4p    = DS_PTR(Quad, q4_va);
            q4p->c       = d1;
            q4p->d       = d2;
            func_020a0eb0(game_camera_get(), q4_va + (u32) offsetof(Quad, c));
            ds_stack_restore(mark);
        }
        return;
    } else {
        obj->f24 = 0;
        return;
    }
}
