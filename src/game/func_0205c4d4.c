/* Converted from lsw2-cpp (func_0205c4d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* One byte struct passed by value to func_02008614. */
typedef struct {
    u8 v;} Byte;

/* Object reached through the control block's item list. */
typedef struct {
    u8 pad[8];
    u8 f8;
    u8 f9;
    u8 fA[5];
    u8 ff;} Item;

/* 0x30 byte control block (see func_0205c324 / func_0205c5d4). */
typedef struct {
    ds_ptr item[7];
    ds_ptr f1c;
    ds_ptr f20;
    ds_ptr f24;
    u16 f28;
    u16 f2a;
    u16 f2c;
    u8 f2e;
    u8 f2f;} Ctrl;

void func_0205c4d4(ds_ptr a0_va, ds_ptr a1, ds_ptr a2, s32 a3, s32 a4) {
    Ctrl *a0 = (a0_va != 0u) ? DS_PTR(Ctrl, a0_va) : NULL;
    ds_ptr obj_va;
    s32 idx;
    s32 flag;
    s32 i;
    ds_ptr mark;
    ds_ptr b_va;
    Byte *b;

    if (a0->f28 == 0xffff) {
        return;
    }
    idx = a3;
    if (idx >= (s32) a0->f2a) {
        idx = (s32) a0->f2a - 1;
    }
    func_0205c924(a0_va, a1);
    func_0205ccd4(a1 + 0x2c);

    /* ARM uses a stack byte slot as the out-param of func_0200af88 (sp+4). */
    mark = ds_stack_mark();
    b_va = ds_stack_alloc((u32)sizeof(Byte));
    b = DS_PTR(Byte, b_va);
    for (i = 0; i < (s32) a0->f2e; i++) {
        ds_ptr item_va = a0->item[i];
        obj_va = func_01ffa478(item_va, idx);
        flag = DS_PTR(Item, obj_va)->ff;
        if (a4 == 0 && flag == 0 && a0->f2f != 0) {
            continue;
        }
        if (flag >= 2) {
            func_0205c9e4(a1 + 0x2c, obj_va, a2);
        } else {
            func_0200af88(b_va, (s8) DS_PTR(Item, item_va)->f9);
            func_02008614(a1 + 0x10, (s32) DS_PTR(Item, item_va)->f8, (s8)b->v, obj_va, a2);
        }
    }
    ds_stack_restore(mark);
}
