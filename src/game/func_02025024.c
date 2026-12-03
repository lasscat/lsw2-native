/* Converted from lsw2-cpp (func_02025024) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Link {
    ds_ptr first;
    ds_ptr next;} Link;

typedef struct Owner {
    u8 pad[0x220];
    Link entries[2];
    u8 count;} Owner;

void func_02025024(ds_ptr self_va, ds_ptr arg1_va) {
    Owner *self = (self_va != 0u) ? DS_PTR(Owner, self_va) : NULL;
    Link *arg1 = (arg1_va != 0u) ? DS_PTR(Link, arg1_va) : NULL;
    int i;
    for (i = 0; i < self->count; i++) {
        Link **p;
        Link **n;
        Link **a = self->entries[i].first;
        n        = a;
        if (a != 0) {
            n = a - 1;
        }
        if (n != 0) {
            continue;
        }
        if (arg1 != 0) {
            arg1 = arg1 + 1;
        }
        if (a != 0) {
            p = ((volatile Owner *) self)->entries[i].first; // FAKE: volatile cast forces reload of first
            while (*p != self->entries + i) {
                p = &(*p)->next;
            }
            *p = self->entries[i].next;
        }
        if (arg1 != 0) {
            self->entries[i].first = arg1;
            self->entries[i].next  = *arg1;
            *arg1                  = self->entries + i;
        } else {
            self->entries[i].first = 0;
            self->entries[i].next  = 0;
        }
        return;
    }
}
