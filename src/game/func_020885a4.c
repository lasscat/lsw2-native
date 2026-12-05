/* Converted from lsw2-cpp (func_020885a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef union {
    struct {
        u8 f00;
        u8 f01;
        u8 f02;
        u8 f03;
    };
    s32 word;
} Byte4;

typedef struct {
    u8 b[30];} T30;

typedef struct {
    u32 f00;
    u8 pad04[0x0D];
    u8 f11[3];} Sub;

void func_020885a4(ds_ptr s_va, s32 i, u8 idx, s32 sel) {
    Sub *s = (s_va != 0u) ? DS_PTR(Sub, s_va) : NULL;
    T30 buf;
    Byte4 bytes;
    ds_ptr mark;
    ds_ptr out_va;
    ds_ptr pair_va;

    buf       = DS_GLOBAL(T30, data_020f0258);
    bytes.f00 = buf.b[idx * 6 + sel * 2];
    bytes.f01 = buf.b[idx * 6 + sel * 2 + 1];
    bytes.f02 = 6;
    bytes.f03 = 5;

    mark    = ds_stack_mark();
    out_va  = ds_stack_alloc(8u);
    pair_va = ds_stack_alloc(4u);
    DS_FIELD_W(u32, out_va, 0u, 0u);
    DS_FIELD_W(u32, out_va, 4u, 0u);
    DS_FIELD_W(s16, pair_va, 0u, (s16) s->f11[i]);
    DS_FIELD_W(s16, pair_va, 2u, 0x12);
    func_02054c80(out_va, s->f00, 0x5a0 - 0xd, 0xd, 0x5a, 0, 0, 0, pair_va, bytes.word);
    ds_stack_restore(mark);
}
