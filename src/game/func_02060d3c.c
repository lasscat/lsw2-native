/* Converted from lsw2-cpp (func_02060d3c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    OBJ_FLAG_REGISTERED    = 0x80000, /* object already holds a table cell */
    OBJ_FLAG_ALT_BANK      = 0x80000000, /* set: use table row 0 */
    GLOBAL_FLAG_FORCE_ROW0 = 0x200,
    INFO_SLOT_MASK         = 0xF000, /* cell index in bits 12..15 of the info word */
    ROW_SIZE               = 0x84,
    CELL_ID_OFFSET         = 4,
    CELL_COUNT_OFFSET      = 5,
    CELL_PTR_OFFSET        = 8,
    NOTIFY_SIZE            = 0x10,
};

/* Picks the table row (0 or 1) for an object. */
static inline u32 get_row(ds_ptr obj) {
    if ((DS_GLOBAL(u32, data_027e02a8) & GLOBAL_FLAG_FORCE_ROW0) != 0) {
        return 0;
    }
    if ((DS_FIELD_R(u32, obj, 8) & OBJ_FLAG_ALT_BANK) != 0) {
        return 0;
    }
    return 1;
}

/* Registers key arg1_va for object arg0: finds a free/matching cell in the row table,
 * records the cell index in the object, bumps the cell's use count and stores the key. */
void func_02060d3c(ds_ptr arg0, ds_ptr arg1_va) {
    u32 slot;
    u32 v;
    u32 row;
    ds_ptr base;
    ds_ptr cell;
    u8 count;
    u8 notify_index;

    if ((DS_FIELD_R(u32, arg0, 0x8) & OBJ_FLAG_REGISTERED) == OBJ_FLAG_REGISTERED) {
        func_02060e6c(arg0);
    }
    slot = func_02060f24(arg1_va, (s32)get_row(arg0));
    v = DS_FIELD_R(u32, arg0, 0x14);
    DS_FIELD_W(u32, arg0, 0x14, (v & ~INFO_SLOT_MASK) | ((slot & 0xF) << 12));
    row = get_row(arg0);
    base = (ds_ptr)((u32)DS_ADDR(data_021041bc) + row * ROW_SIZE);

    cell = (ds_ptr)((u32)base + CELL_ID_OFFSET + (u32)slot * 8);
    DS_FIELD_W(u8, cell, 0, (u8)DS_FIELD_R(u16, arg0, 0xC));
    cell = (ds_ptr)((u32)base + CELL_COUNT_OFFSET + (u32)slot * 8);
    count = DS_FIELD_R(u8, cell, 0);
    DS_FIELD_W(u8, cell, 0, (u8)(count + 1));
    cell = (ds_ptr)((u32)base + CELL_PTR_OFFSET + (u32)slot * 8);
    DS_FIELD_W(ds_ptr, cell, 0, arg1_va);

    notify_index = DS_FIELD_R(u8, base, 0);
    func_02055b84((s32)DS_FIELD_R(u16, arg1_va, (u32)notify_index * 2),
                  (s32)((u32)slot << 4), NOTIFY_SIZE, (s32)row);
    DS_FIELD_W(u32, arg0, 0x8, DS_FIELD_R(u32, arg0, 0x8) | OBJ_FLAG_REGISTERED);
}
