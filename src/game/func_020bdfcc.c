/* Converted from lsw2-cpp (func_020bdfcc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

class Fx {
public:
    s32 v;
    Fx(s32 x) {
        v = x;
    }
};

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
    return (s32) ((s64) a * b + FX_HALF >> 12);
}

typedef struct Filter {
    ds_ptr vtable;
    s32 f4;
    s32 min;
    s32 max;
    s32 mode;
    void update(Owner *owner, Fx arg);} Filter;

/* Mode 0: report items whose key lies in [min, max).
 * Mode 1: compare pos against min/max, offset by scale when the bound is not positive. */
void func_020bdfcc(ds_ptr self, ds_ptr owner_va, s32 arg) {
    Owner *owner = (owner_va != 0u) ? DS_PTR(Owner, owner_va) : NULL;
    Node *n;
    s32 lower;
    s64 scale;

    switch (self->mode) {
        case 0:
            if (arg.v == FX_ONE) {
                for (n = owner->useHead ? owner->head : owner->end; n != owner->end; n = n->next) {
                    if (n->item->key >= self->min && n->item->key < self->max) {
                        DS_VCALL(self, 0x04u, void (*)(ds_ptr, ds_ptr), self, n->item);
                    }
                }
            } else {
                for (n = owner->useHead ? owner->head : owner->end; n != owner->end; n = n->next) {
                    if (n->item->key >= self->min && n->item->key < self->max) {
                        DS_VCALL(self, 0x08u, void (*)(ds_ptr, ds_ptr, s32), self, n->item, arg);
                    }
                }
            }
            break;
        case 1:
            if (arg.v == FX_ONE) {
                Fx lo = (self->min < 0) ? Fx(FX_ONE) : Fx(0);
                Fx hi = (self->max <= 0) ? Fx(FX_ONE) : Fx(0);
                for (n = owner->useHead ? owner->head : owner->end; n != owner->end; n = n->next) {
                    Item *item = n->item;
                    scale      = item->scale;
                    lower      = self->min;
                    lower += fx_mul(scale, lo.v);
                    if (item->pos >= lower && item->pos < self->max + fx_mul(item->scale, hi.v)) {
                        DS_VCALL(self, 0x04u, void (*)(ds_ptr, ds_ptr), self, item);
                    }
                }
            } else {
                Fx lo = (self->min < 0) ? Fx(FX_ONE) : Fx(0);
                Fx hi = (self->max <= 0) ? Fx(FX_ONE) : Fx(0);
                for (n = owner->useHead ? owner->head : owner->end; n != owner->end; n = n->next) {
                    Item *item = n->item;
                    scale      = item->scale;
                    lower      = self->min;
                    lower += fx_mul(scale, lo.v);
                    if (item->pos >= lower && item->pos < self->max + fx_mul(item->scale, hi.v)) {
                        DS_VCALL(self, 0x08u, void (*)(ds_ptr, ds_ptr, s32), self, item, arg);
                    }
                }
            }
            break;
    }
}
