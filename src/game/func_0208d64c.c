/* Converted from lsw2-cpp (func_0208d64c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9;
    u16 fA;} S;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;} Byte4;

typedef struct {
    u32 x;
    u32 y;} Out;

typedef struct {
    s16 a;
    s16 b;} ShortPair;

void func_0208d64c(ds_ptr arg0_va, u8 arg1) {
    S *arg0 = (arg0_va != 0u) ? DS_PTR(S, arg0_va) : NULL;
    ds_ptr mark;
    ds_ptr out_va;
    ds_ptr pair_va;
    u32 idx;
    u8 v0;
    u8 d;
    u8 q;
    s32 bytes;

    if (arg0->fA == 0xffff) {
        return;
    }
    mark    = ds_stack_mark();
    pair_va = ds_stack_alloc(4u);
    out_va  = ds_stack_alloc((u32) sizeof(Out));

    idx = (u32) arg0->f8 * 0x14u;
    v0  = DS_FIELD_R(u8, DS_ADDR(data_020ff495), idx);
    d   = DS_FIELD_R(u8, DS_ADDR(data_020ff4a0), idx);
    q   = (u8) (arg1 * v0) / d;
    bytes = ((s32) v0 << 24) | (0x20 << 16) | ((s32) q << 8);
    DS_FIELD_W(u16, pair_va, 0, 0);
    DS_FIELD_W(u16, pair_va, 2, 0);
    func_02054c80(out_va, arg0_va, (u32) arg0->fA, 0x10d, 1, 0xd0,
                  0, 0, pair_va, bytes);
    ds_stack_restore(mark);
}
