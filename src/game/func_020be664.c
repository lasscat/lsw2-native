/* Converted from lsw2-cpp (func_020be664) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;} Pair;

typedef struct {
    s32 pad[2];
    s32 v0;
    s32 v1;
    s32 flag;} Out;

typedef struct {
    s32 pad;
    s32 a0;
    s32 a1;
    s32 b0;
    s32 b1;} In;

ds_ptr func_020be664(ds_ptr o_va, ds_ptr in_va) {
    Out *o = (o_va != 0u) ? DS_PTR(Out, o_va) : NULL;
    In *in = (in_va != 0u) ? DS_PTR(In, in_va) : NULL;
    Pair a;
    Pair b;
    Pair c;
    Pair d;

    a.y = in->a0;
    a.x = in->a1;
    b.y = in->b0;
    b.x = in->b1;
    if (b.y != 0 || b.x != 0) {
        c       = b;
        o->v0   = c.y;
        o->v1   = c.x;
        o->flag = 1;
    } else {
        d       = a;
        o->v0   = d.y;
        o->v1   = d.x;
        o->flag = 0;
    }
    return in_va + 0x14u;
}
