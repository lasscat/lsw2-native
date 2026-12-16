/* Converted from lsw2-cpp (func_020082a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* ARM: add r0,r6,r5,lsl #2 ; ldr r0,[r0,#0x10] - 4-byte slot stride, +0x10 base. */
ds_ptr func_020082a4(s32 arg0, s32 arg1, s32 arg2) {
    ds_ptr slot_va = (ds_ptr) ((u32) arg0 + (u32) arg2 * 4u + 0x10u);
    ds_ptr p;

    p = DS_FIELD_R(ds_ptr, slot_va, 0);
    if (p == 0) {
        p                          = game_heap_alloc(DS_GLOBAL(u16, data_021019c0), 3, 4);
        DS_FIELD_W(ds_ptr, slot_va, 0, p);
    }
    switch (arg1) {
        case 0:
            p = DS_FIELD_R(ds_ptr, slot_va, 0);
            if (p != 0) {
                DS_FIELD_W(ds_ptr, p, 0x00, DS_ADDR(data_020fcd18));
                DS_FIELD_W(s32, p, 0x04, 0);
                DS_FIELD_W(s32, p, 0x08, 0);
                DS_FIELD_W(s32, p, 0x0c, 0);
                DS_FIELD_W(s32, p, 0x10, 0);
                DS_FIELD_W(s32, p, 0x14, 0);
                DS_FIELD_W(s32, p, 0x18, 0);
                DS_FIELD_W(s32, p, 0x1c, 0);
                DS_FIELD_W(s32, p, 0x20, 0);
                func_0200af88((ds_ptr) ((u32) p + 0x24u), DS_FIELD_R(s32, p, 0x20) - 1);
                DS_FIELD_W(s8, p, 0x25, -1);
                DS_FIELD_W(u8, p, 0x26, 0);
                DS_FIELD_W(ds_ptr, p, 0x00, DS_ADDR(data_020fe4a8));
                DS_FIELD_W(u16, p, 0x28, 0);
                DS_FIELD_W(u16, p, 0x2a, 0);
                DS_FIELD_W(u16, p, 0x2c, 0);
                DS_FIELD_W(s32, p, 0x30, 0);
                DS_FIELD_W(s8, p, 0x25, 0);
            }
            break;
        case 5:
            p = DS_FIELD_R(ds_ptr, slot_va, 0);
            if (p != 0) {
                DS_FIELD_W(ds_ptr, p, 0x00, DS_ADDR(data_020fcd18));
                DS_FIELD_W(s32, p, 0x04, 0);
                DS_FIELD_W(s32, p, 0x08, 0);
                DS_FIELD_W(s32, p, 0x0c, 0);
                DS_FIELD_W(s32, p, 0x10, 0);
                DS_FIELD_W(s32, p, 0x14, 0);
                DS_FIELD_W(s32, p, 0x18, 0);
                DS_FIELD_W(s32, p, 0x1c, 0);
                DS_FIELD_W(s32, p, 0x20, 0);
                func_0200af88((ds_ptr) ((u32) p + 0x24u), DS_FIELD_R(s32, p, 0x20) - 1);
                DS_FIELD_W(s8, p, 0x25, -1);
                DS_FIELD_W(u8, p, 0x26, 0);
                DS_FIELD_W(ds_ptr, p, 0x00, DS_ADDR(data_020fe438));
                DS_FIELD_W(s32, p, 0x28, 0);
                DS_FIELD_W(s32, p, 0x2c, 0);
                DS_FIELD_W(s32, p, 0x30, 0);
                DS_FIELD_W(s8, p, 0x25, 5);
            }
            break;
        case 3:
            p = DS_FIELD_R(ds_ptr, slot_va, 0);
            if (p != 0) {
                DS_FIELD_W(ds_ptr, p, 0x00, DS_ADDR(data_020fcd18));
                DS_FIELD_W(s32, p, 0x04, 0);
                DS_FIELD_W(s32, p, 0x08, 0);
                DS_FIELD_W(s32, p, 0x0c, 0);
                DS_FIELD_W(s32, p, 0x10, 0);
                DS_FIELD_W(s32, p, 0x14, 0);
                DS_FIELD_W(s32, p, 0x18, 0);
                DS_FIELD_W(s32, p, 0x1c, 0);
                DS_FIELD_W(s32, p, 0x20, 0);
                func_0200af88((ds_ptr) ((u32) p + 0x24u), DS_FIELD_R(s32, p, 0x20) - 1);
                DS_FIELD_W(s8, p, 0x25, -1);
                DS_FIELD_W(u8, p, 0x26, 0);
                DS_FIELD_W(ds_ptr, p, 0x00, DS_ADDR(data_020fe484));
                DS_FIELD_W(s32, p, 0x28, (s32) DS_GLOBAL(u32, data_020ff9a8));
                DS_FIELD_W(s32, p, 0x2c, (s32) DS_GLOBAL(u32, data_020ff9a8));
                DS_FIELD_W(s8, p, 0x25, 3);
            }
            break;
        case 11:
            p = DS_FIELD_R(ds_ptr, slot_va, 0);
            if (p != 0) {
                func_0205039c(p);
            }
            break;
    }
    return DS_FIELD_R(ds_ptr, slot_va, 0);
}
