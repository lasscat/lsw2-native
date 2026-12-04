/* Converted from lsw2-cpp (func_0208830c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    ds_ptr f00;
    u16 f04;} Head;

typedef struct {
    s16 f00;
    s16 f02;} Pair;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;} Byte4;

typedef struct {
    u8 f00[8];} Out;

void func_0208830c(ds_ptr s_va, ds_ptr p, s32 v) {
    Head *s = (s_va != 0u) ? DS_PTR(Head, s_va) : NULL;
    ds_ptr mark = ds_stack_mark();
    ds_ptr out_va = ds_stack_alloc((u32)sizeof(Out));
    ds_ptr pair_va = ds_stack_alloc((u32)sizeof(Pair));
    Pair *pair = DS_PTR(Pair, pair_va);

    s->f00    = p;
    s->f04    = (u16) v;
    pair->f00 = 0;
    pair->f02 = 0;

    func_02054c80(out_va, p, 0x593, 2, v, 0, 0, 0x100, pair_va, 0);
    ds_stack_restore(mark);
}
