/* Converted from lsw2-cpp (func_020672a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad_0[8];
    ds_ptr f8;
    u8 pad_c[0xe];
    u16 f1a;} ObjA;

typedef struct {
    u8 pad_0[0xc];
    ds_ptr f0c;} ListA;

typedef struct {
    u8 pad_0[8];
    u16 off;
    u8 pad_a[6];
    u16 tbl[1];} ThingA;

void func_020672a4(ds_ptr a0_va, ds_ptr a1_va, ds_ptr a2_va) {
    ObjA *a0 = (a0_va != 0u) ? DS_PTR(ObjA, a0_va) : NULL;
    ListA *a1 = (a1_va != 0u) ? DS_PTR(ListA, a1_va) : NULL;
    ThingA *a2 = (a2_va != 0u) ? DS_PTR(ThingA, a2_va) : NULL;
    u16 count;
    ds_ptr p;
    ds_ptr tbl;
    ds_ptr q;
    u32 i;

    count = a0->f1a;
    if (count == 0) {
        return;
    }
    p = a1->f0c;
    if (p != 0) {
        p = func_020e4600(p, count, 8, 0, DS_ADDR(func_02067a80), 0);
    }
    a0->f8  = p;
    a1->f0c = a1->f0c + (u32)count * 8 + 8;

    tbl = a2_va + 0x10 + (u32)a2->off;
    q   = tbl + (u32)count * 2;
    for (i = 0; i < count; i++) {
        func_02067a90(a0->f8 + i * 8, (s32)q,
                      (s32)(tbl + (u32)DS_FIELD_R(u16, tbl, i * 2)));
        q += DS_FIELD_R(u8, q, 0) + 1;
    }
}
