/* Converted from lsw2-cpp (func_02093d88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    ds_ptr begin;
    s32 size;
    s32 cap;
} Vec;

static inline void swap_s32(s32 *a, s32 *b) {
    s32 t = *a;
    *a    = *b;
    *b    = t;
}

static inline void swap_ptr(ds_ptr *a, ds_ptr *b) {
    ds_ptr t = *a;
    *a       = *b;
    *b       = t;
}

void func_02093d88(ds_ptr self_va, u32 n) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr tmp_va  = ds_stack_alloc((u32) sizeof(Vec));
    Vec *self      = DS_PTR(Vec, self_va);
    Vec *tmp       = DS_PTR(Vec, tmp_va);
    ds_ptr old;
    s32 diff;
    s32 bytes;
    s32 cnt;

    tmp->begin = 0u;
    tmp->size  = 0;
    tmp->cap   = 0;
    func_02093eac(tmp_va, n, 0u);
    old   = self->begin;
    diff  = (s32) ((old + (u32) self->size * 4u) - old);
    cnt   = diff / 4;
    bytes = cnt * 4;
    ds_memcpy(tmp->begin + (u32) tmp->size * 4u, old, (u32) bytes);
    ds_memset(old, 0, (u32) bytes);
    tmp->size += cnt;
    self->size = 0;
    swap_s32(&self->cap, &tmp->cap);
    swap_ptr(&self->begin, &tmp->begin);
    swap_s32(&self->size, &tmp->size);
    func_02093e68(tmp_va);
    ds_stack_restore(sp_mark);
}
