/* Converted from lsw2-cpp (func_02025198) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Node {
    s32 x0;
    ds_ptr next;
    u32 flags;} Node;

typedef struct Entry {
    ds_ptr first;
    ds_ptr second;} Entry;

typedef struct Owner {
    u8 pad[0x220];
    Entry entries[2];
    u8 count;} Owner;

void func_02025198(ds_ptr self_va) {
    Owner *self = (self_va != 0u) ? DS_PTR(Owner, self_va) : NULL;
    int i;
    for (i = 0; i < self->count; i++) {
        Node **p;
        Node **prev;
        u8 *a = (u8 *) self->entries[i].first;
        u8 *n = a;
        if (a != 0) {
            n = a - 4;
        }
        if (n == 0) {
            continue;
        }
        if (a != 0) {
            a = a - 4;
        }
        ((Node *) a)->flags |= 2;
        prev = 0;
        p    = self->entries[i].first;
        if (p != 0) {
            while (*p != (Node *) (self->entries + i)) {
                p    = &(*p)->next;
                prev = 0;
            }
            *p = self->entries[i].second;
        }
        if (prev != 0) {
            self->entries[i].first  = prev;
            self->entries[i].second = *prev;
            *prev                   = (Node *) (self->entries + i);
        } else {
            self->entries[i].first  = 0;
            self->entries[i].second = 0;
        }
    }
}
