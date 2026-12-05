/* Converted from lsw2-cpp (func_0206d6cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;} Byte4;

typedef struct {
    s16 f00;
    s16 f02;} ShortPair;

typedef struct {
    u8 f00[8];} Byte8;

typedef struct {
    u8 pad00[0x24];
    u16 f24;} Obj;

void func_0206d6cc(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    ds_ptr mark;
    ds_ptr out_va;
    ds_ptr pair_va;
    ShortPair *pair;

    /* out/pair addresses are passed to func_02054c80 as ds_ptr, so place them
     * in the DS scratch arena instead of on the host stack. */
    mark    = ds_stack_mark();
    out_va  = ds_stack_alloc(0x8);
    pair_va = ds_stack_alloc(0x4);
    pair = DS_PTR(ShortPair, pair_va);

    {
        Byte4 bytes;

        bytes.f00 = 0;
        bytes.f01 = 0;
        bytes.f02 = 0;
        bytes.f03 = 0;
        pair->f00  = 0;
        pair->f02  = 0;
        func_02054c80(out_va, (ds_ptr) ((u32) self_va + 8), 0x1397, 0x100, 1,
                      (u32) self->f24 << 4, 0, 0x10, pair_va, *(s32 *) &bytes);
        func_020536a8((ds_ptr) ((u32) self_va + 8), 1);
    }
    {
        Byte4 bytes;

        bytes.f00 = 0;
        bytes.f01 = 0;
        bytes.f02 = 0;
        bytes.f03 = 0;
        pair->f00  = 0;
        pair->f02  = 0;
        func_02054c80(out_va, (ds_ptr) ((u32) self_va + 0x10), 0x1398, 0x101, 0x1cb,
                      (u32) self->f24 << 4, 0, 0x10, pair_va, *(s32 *) &bytes);
        func_020536a8((ds_ptr) ((u32) self_va + 0x10), 1);
    }
    ds_stack_restore(mark);
}
