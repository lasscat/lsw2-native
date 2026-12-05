/* Converted from lsw2-cpp (func_0206d4d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;

typedef struct {
    s32 a;
    s32 b;} Pair;

typedef struct {
    ds_ptr vtbl;
    s8 pad4[4];
    Pair pairs[2];
    s32 f18;
    s32 f1c;
    u16 pad20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u16 f2a;} Obj;

ds_ptr func_0206d4d0(ds_ptr self_va, s32 arg1, u16 arg2, s32 arg3, s32 arg4) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    ds_ptr p;
    func_02062694(self_va, 0, 0);
    self->vtbl = DS_ADDR(data_020fe8bc);
    p          = self_va + 8;
    do {
        func_020534e0(p);
        p += 8;
    } while (p < self_va + 0x18);
    self->f18 = 0;
    self->f1c = arg1;
    self->f22 = 0;
    self->f24 = arg2;
    self->f26 = 0;
    self->f28 = 0;
    self->f2a = 1;
    func_020534f4(self_va + 8, self->f1c, arg3, DS_FIELD_R(u16, DS_ADDR(data_020edeb8), 2));
    func_020534f4(self_va + 0x10, self->f1c, arg4, DS_FIELD_R(u16, DS_ADDR(data_020edeb8), 0));
    func_020536a8(self_va + 8, 0);
    func_020536a8(self_va + 0x10, 0);
    return self_va;
}
