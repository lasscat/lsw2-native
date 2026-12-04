/* Converted from lsw2-cpp (func_02027470) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} H;

typedef struct {
    s16 v;} S;

typedef struct {
    u16 v;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;} Key;

typedef struct {
    u8 pad[0xca];
    u16 fca;} Target;

typedef struct {
    H a;
    H b;
    H c;} Loc;

void func_02027470(ds_ptr out_va, ds_ptr t_va, u16 h) {
    Key *out = (out_va != 0u) ? DS_PTR(Key, out_va) : NULL;
    Target *t = (t_va != 0u) ? DS_PTR(Target, t_va) : NULL;
    Loc l;
    s32 d;

    func_0202732c(out_va);
    l.b.v  = t->fca;
    l.c.v  = h - l.b.v;
    l.a    = l.c;
    out->v = l.a.v;
    d      = *(s16 *) &l.c;
    if (d < 0) {
        d = -d;
    }
    if (d > 0x5555) {
        out->f2 = 0;
    } else {
        out->f2 = 1;
    }
    out->f4 = 100;
    out->f5 = 100;
}
