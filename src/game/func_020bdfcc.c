/* Converted from lsw2-cpp (func_020bdfcc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Item {
    u8 pad0[0x70];
    s32 pos;
    s32 scale;
    s32 key;} Item;

typedef struct Node {
    ds_ptr item;
    ds_ptr next;} Node;

typedef struct Owner {
    u8 pad0[0x30C];
    s32 useHead;
    ds_ptr head;
    ds_ptr end;} Owner;

enum {
    FX_ONE  = 0x1000,
    FX_HALF = 0x800
};

/* 20.12 fixed-point multiply, rounded */
static inline s32 fx_mul(s32 a, s32 b) {
    return (s32)(((s64)a * b + FX_HALF) >> 12);
}

typedef struct Filter {
    ds_ptr vtable;
    s32 f4;
    s32 min;
    s32 max;
    s32 mode;} Filter;

/* Mode 0: report items whose key lies in [min, max).
 * Mode 1: compare pos against min/max, offset by scale when the bound is not positive. */
void func_020bdfcc(ds_ptr self_va, ds_ptr owner_va, s32 arg) {
    Filter *self = DS_PTR(Filter, self_va);
    Owner *owner = DS_PTR(Owner, owner_va);
    ds_ptr n_va;

    switch (self->mode) {
        case 0:
            if (arg == FX_ONE) {
                for (n_va = owner->useHead ? owner->head : owner->end;
                     n_va != owner->end;
                     n_va = DS_FIELD_R(ds_ptr, n_va, 4)) {
                    ds_ptr item_va = DS_FIELD_R(ds_ptr, n_va, 0);
                    s32 key = DS_FIELD_R(s32, item_va, 0x78);
                    if (key >= self->min && key < self->max) {
                        DS_VCALL(self_va, 0x4u, void (*)(ds_ptr, ds_ptr),
                                 self_va, item_va);
                    }
                }
            } else {
                for (n_va = owner->useHead ? owner->head : owner->end;
                     n_va != owner->end;
                     n_va = DS_FIELD_R(ds_ptr, n_va, 4)) {
                    ds_ptr item_va = DS_FIELD_R(ds_ptr, n_va, 0);
                    s32 key = DS_FIELD_R(s32, item_va, 0x78);
                    if (key >= self->min && key < self->max) {
                        DS_VCALL(self_va, 0x8u, void (*)(ds_ptr, ds_ptr, s32),
                                 self_va, item_va, arg);
                    }
                }
            }
            break;
        case 1:
            if (arg == FX_ONE) {
                s32 lo = (self->min < 0) ? FX_ONE : 0;
                s32 hi = (self->max <= 0) ? FX_ONE : 0;
                for (n_va = owner->useHead ? owner->head : owner->end;
                     n_va != owner->end;
                     n_va = DS_FIELD_R(ds_ptr, n_va, 4)) {
                    ds_ptr item_va = DS_FIELD_R(ds_ptr, n_va, 0);
                    s32 scale = DS_FIELD_R(s32, item_va, 0x74);
                    s32 pos = DS_FIELD_R(s32, item_va, 0x70);
                    s32 lower = self->min + fx_mul(scale, lo);
                    if (pos >= lower && pos < self->max + fx_mul(scale, hi)) {
                        DS_VCALL(self_va, 0x4u, void (*)(ds_ptr, ds_ptr),
                                 self_va, item_va);
                    }
                }
            } else {
                s32 lo = (self->min < 0) ? FX_ONE : 0;
                s32 hi = (self->max <= 0) ? FX_ONE : 0;
                for (n_va = owner->useHead ? owner->head : owner->end;
                     n_va != owner->end;
                     n_va = DS_FIELD_R(ds_ptr, n_va, 4)) {
                    ds_ptr item_va = DS_FIELD_R(ds_ptr, n_va, 0);
                    s32 scale = DS_FIELD_R(s32, item_va, 0x74);
                    s32 pos = DS_FIELD_R(s32, item_va, 0x70);
                    s32 lower = self->min + fx_mul(scale, lo);
                    if (pos >= lower && pos < self->max + fx_mul(scale, hi)) {
                        DS_VCALL(self_va, 0x8u, void (*)(ds_ptr, ds_ptr, s32),
                                 self_va, item_va, arg);
                    }
                }
            }
            break;
    }
}
