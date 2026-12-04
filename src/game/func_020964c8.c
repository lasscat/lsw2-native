/* Converted from lsw2-cpp (func_020964c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 f1c;
    u8 f1d;
    u8 f1e;
    u8 f1f;
} A;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} B;

s32 func_020964c8(ds_ptr a_va, ds_ptr b_va) {
    A *a = (a_va != 0u) ? DS_PTR(A, a_va) : NULL;
    B *b = (b_va != 0u) ? DS_PTR(B, b_va) : NULL;
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr tmp_va = ds_stack_alloc(24u);
    s32 t;
    s32 v;
    s32 lo;

    func_02007f24(tmp_va + 0x14u, 0.5);
    t = DS_FIELD_R(s32, tmp_va, 0x14u);
    v = (s32)(((u64)((s64)a->f10 * t + 0x800)) >> 12);
    lo = a->f4 - v;
    if (b->f0 < lo) {
        goto fail;
    }

    func_02007f24(tmp_va + 0x10u, 0.5);
    t = DS_FIELD_R(s32, tmp_va, 0x10u);
    v = (s32)(((u64)((s64)a->f10 * t + 0x800)) >> 12);
    lo = a->f4 + v;
    if (b->f0 > lo) {
        goto fail;
    }

    func_02007f24(tmp_va + 0x0Cu, 0.5);
    t = DS_FIELD_R(s32, tmp_va, 0x0Cu);
    v = (s32)(((u64)((s64)a->f18 * t + 0x800)) >> 12);
    lo = a->fc - v;
    if (b->f8 < lo) {
        goto fail;
    }

    func_02007f24(tmp_va + 0x08u, 0.5);
    t = DS_FIELD_R(s32, tmp_va, 0x08u);
    v = (s32)(((u64)((s64)a->f18 * t + 0x800)) >> 12);
    lo = a->fc + v;
    if (b->f8 > lo) {
        goto fail;
    }

    if (a->f1f != 0u) {
        ds_stack_restore(sp_mark);
        return 1;
    }

    func_02007f24(tmp_va + 0x04u, 0.5);
    t = DS_FIELD_R(s32, tmp_va, 0x04u);
    v = (s32)(((u64)((s64)a->f14 * t + 0x800)) >> 12);
    lo = a->f8 - v;
    if (b->f4 < lo) {
        goto fail;
    }

    func_02007f24(tmp_va, 0.5);
    t = DS_FIELD_R(s32, tmp_va, 0u);
    v = (s32)(((u64)((s64)a->f14 * t + 0x800)) >> 12);
    lo = a->f8 + v;
    if (b->f4 <= lo) {
        ds_stack_restore(sp_mark);
        return 1;
    }

fail:
    ds_stack_restore(sp_mark);
    return 0;
}
