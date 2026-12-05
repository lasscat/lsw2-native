/* Converted from lsw2-cpp (func_0206846c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    NUM_ITEMS_ALL  = 8,
    NUM_ITEMS_ROW  = 4,
    NIB_OFF        = 14,
    NIB_ON         = 15,
    NIB_SHIFT      = 12,
    NIB_MASK       = 0xf000u,
    ROW_START_X    = 0x28000,
    ROW_STEP_X     = 0x30000,
    ROW_Y          = 0x48000,
    TABLE_ITEM_OFS = 0x4cu
};

/* Sets up the screen's list of 8 items, then (if enabled) lays out the first 4
 * in a row and picks each one's 4-bit state from the per-item table. */
void func_0206846c(ds_ptr arg0_va) {
    ds_ptr list_va;
    ds_ptr item_va;
    u32 i;
    u32 j;
    s32 pos;

    func_02055ba4(0xf52, 0x20, 0xd0, 0x10, 1);
    func_02055ba4(0xf52, 0x40, 0xe0, 0x10, 1);
    func_0205e938(arg0_va + 0xcu, DS_ADDR(data_020ede22), 0xa, 1);

    for (i = 0; i < NUM_ITEMS_ALL; i++) {
        list_va = DS_FIELD_R(ds_ptr, arg0_va, 0xc);
        item_va = DS_FIELD_R(ds_ptr, (u32)(list_va + (u32)(i * 4)), 8);
        DS_FIELD_W(u8, item_va, 0x45, (u8)(DS_FIELD_R(u8, item_va, 0x45) | 1u));
        list_va = DS_FIELD_R(ds_ptr, arg0_va, 0xc);
        item_va = DS_FIELD_R(ds_ptr, (u32)(list_va + (u32)(i * 4)), 8);
        DS_FIELD_W(u8, item_va, 0x46, 0);
    }
    func_0205ea84(arg0_va + 0xcu, 1);

    if (DS_FIELD_R(u8, arg0_va, 0x35) == 0) {
        return;
    }
    func_020691a0((s32)arg0_va);

    pos = ROW_START_X;
    for (j = 0; j < NUM_ITEMS_ROW; j++) {
        u32 entry = DS_FIELD_R(u32, DS_ADDR(data_0210930c),
                               (u32)(TABLE_ITEM_OFS + j * 4));
        u32 n = (entry == 0) ? (u32)NIB_OFF : (u32)NIB_ON;

        list_va = DS_FIELD_R(ds_ptr, arg0_va, 0xc);
        item_va = DS_FIELD_R(ds_ptr, (u32)(list_va + (u32)(j * 4)), 8);
        {
            u32 w = DS_FIELD_R(u32, item_va, 0x14);
            w = (w & ~NIB_MASK) | (n << NIB_SHIFT);
            DS_FIELD_W(u32, item_va, 0x14, w);
        }
        list_va = DS_FIELD_R(ds_ptr, arg0_va, 0xc);
        item_va = DS_FIELD_R(ds_ptr, (u32)(list_va + (u32)(j * 4)), 8);
        DS_FIELD_W(s32, item_va, 0x4c, pos);
        DS_FIELD_W(s32, item_va, 0x50, ROW_Y);
        pos += ROW_STEP_X;
    }
}
