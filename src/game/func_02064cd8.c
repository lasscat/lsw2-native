/* Converted from lsw2-cpp (func_02064cd8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 f0;
    u16 f2;} Head;

typedef struct {
    u8 pad0[6];
    u16 count;
    u8 pad1[4];
    u16 list[1];} Tbl;

void func_02064cd8(ds_ptr arg0_va, u32 arg1, s32 arg2, u32 arg3) {
    Head *arg0 = (arg0_va != 0u) ? DS_PTR(Head, arg0_va) : NULL;
    s32 acc;
    u32 i;
    ds_ptr tbl;
    ds_ptr p;
    u32 off;

    tbl = func_0205ab44(arg0->f2);
    acc = 0;
    i   = 0;
    if (i < DS_FIELD_R(u16, tbl, 0x6)) {
        u32 offA = (arg3 << 21) + 0x6400000u + (arg1 << 5);
        u32 offB = (arg3 << 21) + 0x6400000u + (arg1 << 6);
        do {
            p = tbl + 0xcu + (u32)DS_FIELD_R(u16, tbl, 0xc + i * 2u);
            if (arg2 == 0) {
                off = (u32)acc + offA;
            } else {
                off = (u32)acc + offB;
            }
            acc += ((s32)DS_FIELD_R(u8, p, 0x2) * (s32)DS_FIELD_R(u8, p, 0x3)) >> 1;
            func_02059efc(func_0205ab44(arg0->f0) + (u32)DS_FIELD_R(u16, p, 0x4), off);
            i++;
        } while (i < DS_FIELD_R(u16, tbl, 0x6));
    }
}
