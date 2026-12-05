/* Converted from lsw2-cpp (func_02056d00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[8];
    u16 value;
    u16 limits[5];
    u8 pad1[0x23 - 0x14];
    u8 flag;
    u8 pad2[0x40 - 0x24];} Slot;

typedef struct {
    u8 pad[0x2240];
    Slot slots[4];} Big;

void func_02056d00(s32 arg0, ds_ptr arg1) {
    ds_ptr mark;
    ds_ptr sp0_va;
    u32 i;
    u32 j;

    if ((DS_GLOBAL(s32, data_027e02a8) & 0x40) &&
        (DS_VCALL(DS_GLOBAL(ds_ptr, data_021092f4), 0x1C, s32 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_021092f4)) == 0)) {
        func_02097bfc(DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1), 0, 0);
        mark   = ds_stack_mark();
        sp0_va = ds_stack_alloc(0x1C);
        DS_FIELD_W(u8, sp0_va, 0, DS_FIELD_R(u8, arg1, 3));
        DS_FIELD_W(u8, sp0_va, 1, DS_FIELD_R(u8, arg1, 4));
        DS_FIELD_W(u8, sp0_va, 2, DS_FIELD_R(u8, arg1, 5));
        DS_FIELD_W(u8, sp0_va, 3, DS_FIELD_R(u8, arg1, 6));
        DS_FIELD_W(u8, sp0_va, 4, DS_FIELD_R(u8, arg1, 7));
        DS_FIELD_W(u8, sp0_va, 5, DS_FIELD_R(u8, arg1, 2));
        func_020b04f0(DS_ADDR(data_0210794c), 0x22, sp0_va, 0xFF);
        ds_stack_restore(mark);
        return;
    }
    if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
        return;
    }
    func_02097bfc(DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1), 0, 0);
    if (DS_FIELD_R(u8, arg1, 3) != 0) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 5; j++) {
                DS_GLOBAL(Big, data_02104d90).slots[i].limits[j] = 250;
            }
            DS_GLOBAL(Big, data_02104d90).slots[i].value = 100;
            DS_GLOBAL(Big, data_02104d90).slots[i].flag  = 0;
        }
        if (DS_FIELD_R(u8, arg1, 4) != 100) {
            DS_GLOBAL(Big, data_02104d90).slots[0].value = DS_FIELD_R(u8, arg1, 4);
            DS_GLOBAL(Big, data_02104d90).slots[0].flag  = 1;
        }
        if (DS_FIELD_R(u8, arg1, 5) != 100) {
            DS_GLOBAL(Big, data_02104d90).slots[1].value = DS_FIELD_R(u8, arg1, 5);
            DS_GLOBAL(Big, data_02104d90).slots[1].flag  = 1;
        }
        if (DS_FIELD_R(u8, arg1, 6) != 100) {
            DS_GLOBAL(Big, data_02104d90).slots[2].value = DS_FIELD_R(u8, arg1, 6);
            DS_GLOBAL(Big, data_02104d90).slots[2].flag  = 1;
        }
        if (DS_FIELD_R(u8, arg1, 7) != 100) {
            DS_GLOBAL(Big, data_02104d90).slots[3].value = DS_FIELD_R(u8, arg1, 7);
            DS_GLOBAL(Big, data_02104d90).slots[3].flag  = 1;
        }
    }
    DS_FIELD_W(s32, DS_ADDR(data_02102900), 0x58, DS_FIELD_R(u8, arg1, 2));
}
