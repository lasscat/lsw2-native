/* Converted from lsw2-cpp (func_020578f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} Fx;

typedef struct {
    Fx a;
    Fx b;
    Fx c;
    Fx d;
    u8 flag;} Input;

typedef struct {
    Fx d;
    Fx c;
    Fx b;
    Fx a;
    Fx newD;
    Fx newC;
    Fx newB;
    Fx newA;} Loc;

void func_020578f4(s32 arg0, ds_ptr arg1_va) {
    Input *arg1 = (arg1_va != 0u) ? DS_PTR(Input, arg1_va) : NULL;
    Loc l;
    u8 flag;
    ds_ptr g;

    l.newD                     = arg1->d;
    l.d                        = l.newD;
    l.newC                     = arg1->c;
    l.c                        = l.newC;
    l.newB                     = arg1->b;
    l.b                        = l.newB;
    l.newA                     = arg1->a;
    l.a                        = l.newA;
    flag                       = arg1->flag;
    g                          = game_camera_get();
    DS_FIELD_W(u8, g, 0x378, flag);
    DS_FIELD_W(s32, g, 0x380, l.a.v);
    DS_FIELD_W(s32, g, 0x384, l.b.v);
    DS_FIELD_W(s32, g, 0x388, l.c.v);
    DS_FIELD_W(s32, g, 0x38c, l.d.v);
}
