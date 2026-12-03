/* Converted from lsw2-cpp (func_02028db8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Rect12 {
    s32 a;
    s32 b;
    s32 c;} Rect12;

typedef struct Short3 {
    s16 x;
    s16 y;
    s16 z;} Short3;

typedef struct Big {
    u8 data[0x48];} Big;

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

class Owner {
public:
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    ds_ptr child;
};

void func_02028db8(ds_ptr self) {
    Short3 s;
    Rect12 q;
    Rect12 r;
    Big big;
    s32 p;
    Rect12 *qp;
    Short3 *sp;
    ds_ptr obj;

    obj = (ds_ptr) func_0205e80c(444, 3, 4);
    if (obj != NULL) {
        qp  = &q;
        sp  = &s;
        q.a = 0x1000;
        q.b = 0x1000;
        s.x = 0;
        s.y = 0;
        s.z = 0;
        q.c = DS_ADDR(data_020fdbb0)[2];
        p   = self->f8;
        if (p != 0) {
            p -= 4;
        }
        func_02029398(&r, p);
        func_020accac(&big, &r, sp, qp);
        obj = func_0200ff50(obj, 512, 338, 0, &big);
    }
    self->child = obj;
    DS_VCALL(self->child, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self->child, 0, 1, 1, 0);
    DS_VCALL(self->child, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self->child, 138, 1, 1, 0);
}
