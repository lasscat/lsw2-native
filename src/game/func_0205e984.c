/* Converted from lsw2-cpp (func_0205e984) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad[8];
    u32 f8;
    u8 pad2[0x40];
    s32 f4c;
    s32 f50;} Obj;

typedef struct {
    ds_ptr f0;
    u16 pad[1];
    u16 f6;} A0;

typedef struct {
    u8 pad[6];
    s16 f6;
    s16 f8;
    u8 fa;
    u8 fb;} A1;

void func_0205e984(ds_ptr a0_va, ds_ptr a1_va, s32 a2, ds_ptr a3) {
    A0 *a0 = (a0_va != 0u) ? DS_PTR(A0, a0_va) : NULL;
    A1 *a1 = (a1_va != 0u) ? DS_PTR(A1, a1_va) : NULL;
    Obj *p;
    u8 fb;

    p = func_0205e80c(0x80, 0, 4);
    if (p) {
        p = func_0201abbc(p, a3);
    }
    a0->f0[a2] = p;
    fb         = a1->fb;
    func_02060cd0(a0->f0[a2], fb, (a0->f0[a2]->f8 & 0x80000000) ? 0 : 1);
    clearDataAndInstructionCache(a0->f0[a2], a1);
    func_0201b318(a0->f0[a2], a1->fa);
    a0->f0[a2]->f4c = a1->f6 << 12;
    a0->f0[a2]->f50 = a1->f8 << 12;
    a0->f6          = a0->f6 + 1;
}
