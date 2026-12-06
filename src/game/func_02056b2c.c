/* Converted from lsw2-cpp (func_02056b2c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vt {
    ds_ptr slots[7];
    s32 (*check)(void *self);} Vt;

typedef struct Iface {
    ds_ptr vt;} Iface;

typedef struct Slot {
    u8 pad0[8];
    u16 level;
    u16 vals[5];
    u8 pad1[0x23 - 0x14];
    u8 dirty;
    u8 pad2[0x40 - 0x24];} Slot;

typedef struct Table {
    u8 pad[0x2240];
    struct Slot slot[4];} Table;

typedef s32 (*CheckFn)(ds_ptr);

void func_02056b2c(ds_ptr unused, ds_ptr msg_va) {
    u8 *msg = (msg_va != 0u) ? DS_PTR(u8, msg_va) : NULL;
    ds_ptr iface = *DS_PTR(ds_ptr, DS_ADDR(data_021092f4));
    u32 i;
    u32 j;

    if ((DS_GLOBAL(u32, data_027e02a8) & 0x40) && (DS_VCALL(iface, 0x1C, CheckFn, iface) == 0)) {
        ds_ptr mark;
        ds_ptr buf_va;
        u8 *buf;
        func_02097bfc(msg[0], msg[1], 0, 1);
        mark = ds_stack_mark();
        buf_va = ds_stack_alloc(28);
        buf = DS_PTR(u8, buf_va);
        buf[0] = msg[3];
        buf[1] = msg[4];
        buf[2] = msg[5];
        buf[3] = msg[6];
        buf[4] = msg[7];
        buf[5] = msg[2];
        func_020b04f0(DS_ADDR(data_0210794c), 0x22, buf_va, 0xff);
        ds_stack_restore(mark);
        return;
    }
    if (DS_GLOBAL(u32, data_027e02a8) & 0x40) {
        return;
    }
    func_02097bfc(msg[0], msg[1], 0, 1);
    if (msg[3] != 0) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 5; j++) {
                DS_GLOBAL(struct Table, data_02104d90).slot[i].vals[j] = 250;
            }
            DS_GLOBAL(struct Table, data_02104d90).slot[i].level = 100;
            DS_GLOBAL(struct Table, data_02104d90).slot[i].dirty = 0;
        }
        if (msg[4] != 100) {
            DS_GLOBAL(struct Table, data_02104d90).slot[0].level = msg[4];
            DS_GLOBAL(struct Table, data_02104d90).slot[0].dirty = 1;
        }
        if (msg[5] != 100) {
            DS_GLOBAL(struct Table, data_02104d90).slot[1].level = msg[5];
            DS_GLOBAL(struct Table, data_02104d90).slot[1].dirty = 1;
        }
        if (msg[6] != 100) {
            DS_GLOBAL(struct Table, data_02104d90).slot[2].level = msg[6];
            DS_GLOBAL(struct Table, data_02104d90).slot[2].dirty = 1;
        }
        if (msg[7] != 100) {
            DS_GLOBAL(struct Table, data_02104d90).slot[3].level = msg[7];
            DS_GLOBAL(struct Table, data_02104d90).slot[3].dirty = 1;
        }
    }
    DS_FIELD_W(u32, DS_ADDR(data_02102900), 0x58u, msg[2]);
}
