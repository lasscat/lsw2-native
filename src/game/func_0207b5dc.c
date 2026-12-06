/* Converted from lsw2-cpp (func_0207b5dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"
#include <string.h>

typedef struct {
    s16 f00;
    s16 f02;} ShortPair;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;} Byte4;

typedef struct {
    u8 pad00[0x14];
    ds_ptr f14;} Unk_0207b5dc;

typedef struct {
    u8 f00[8];} Byte8;

void func_0207b5dc(ds_ptr p_va, s32 a, s32 b) {
    Unk_0207b5dc *p = (p_va != 0u) ? DS_PTR(Unk_0207b5dc, p_va) : NULL;
    ds_ptr mark     = ds_stack_mark();
    ds_ptr out_va   = ds_stack_alloc((u32) sizeof(Byte8));
    ds_ptr pair_va  = ds_stack_alloc((u32) sizeof(ShortPair));
    ShortPair *pair = DS_PTR(ShortPair, pair_va);
    Byte4 bytes;

    memset(DS_PTR(u8, out_va), 0, sizeof(Byte8));
    pair->f00 = DS_PTR(s16, DS_ADDR(data_020ff02c))[a * 2];
    pair->f02 = DS_PTR(s16, DS_ADDR(data_020ff02e))[a * 2];
    bytes     = DS_PTR(Byte4, DS_ADDR(data_020ff024))[b];
    func_02054c80(out_va, p->f14, DS_PTR(u16, DS_ADDR(data_020ee670))[a],
                  269, a * 24 + 1, 64, 0, 0, pair_va,
                  (s32)((u32)bytes.f00 | ((u32)bytes.f01 << 8) |
                        ((u32)bytes.f02 << 16) | ((u32)bytes.f03 << 24)));
    ds_stack_restore(mark);
}
