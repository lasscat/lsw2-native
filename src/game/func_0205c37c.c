/* Converted from lsw2-cpp (func_0205c37c) for lsw2-native (32-bit NDS Virtual Arena). */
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

s32 func_0205c37c(ds_ptr a0_va, ds_ptr a1, s32 a2, ds_ptr a3, s32 a4) {
    Ctrl *a0 = (a0_va != 0u) ? DS_PTR(Ctrl, a0_va) : NULL;
    ds_ptr cursor;    /* DS word slot, ARM sp+0x8 */
    ds_ptr byte_slot; /* DS byte slot, ARM sp+0x4 */
    ds_ptr mark;
    ds_ptr item;
    ds_ptr obj;
    s32 flag;
    s32 i;
    s8 bv;

    a0->f28 = (u16) a2;
    a0->f2c = (u16) a4;
    if (a2 == 0xffff) {
        return 0;
    }

    mark = ds_stack_mark();
    cursor = ds_stack_alloc(4);
    DS_FIELD_W(ds_ptr, cursor, 0, func_0205ab58(a2));
    func_01ffa408(cursor);
    a0->f2a = (u16) func_01ffa408(cursor);
    a0->f2e = (u8) func_01ffa408(cursor);
    func_01ffa408(cursor);
    if (a4 >= (s32) a0->f2a) {
        a4 = (s32) a0->f2a - 1;
    }
    /* No early return here: ARM `cmp r0,#0; ble .L_0205c4c4` simply skips
     * the loop and reaches the single final `mov r0,#1; pop`. Keeping the
     * baseline `for (i = 0; i < (s32)a0->f2e; i++)` preserves that control
     * flow, the two-return count and the full game call set. */
    byte_slot = ds_stack_alloc(4);
    for (i = 0; i < (s32) a0->f2e; i++) {
        item = func_0205e80c(0xc, 3, 4);
        if (item != 0u) {
            item = func_0205c0bc(item);
        }
        DS_FIELD_W(ds_ptr, a0_va, (u32) i << 2, item);
        func_0205c8d4(a0_va, (s32) cursor, i, a0->f2a);
        obj = func_01ffa478(DS_FIELD_R(ds_ptr, a0_va, (u32) i << 2), a4);
        flag = DS_FIELD_R(u8, obj, 0xf);
        if (flag == 0 && DS_FIELD_R(u8, a0_va, 0x2f) != 0) {
            continue;
        }
        if (flag >= 2) {
            func_0205c9e4(a1 + 0x2cu, obj, a3);
        } else {
            func_0200af88(byte_slot, (s8) DS_FIELD_R(u8, item, 9));
            bv = (s8) DS_FIELD_R(u8, byte_slot, 0);
            func_02008614(a1 + 0x10u, DS_FIELD_R(u8, item, 8), bv, obj, a3);
        }
    }
    ds_stack_restore(mark);
    return 1;
}
