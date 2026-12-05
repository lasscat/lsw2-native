/* Converted from lsw2-cpp (func_02055210) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Node {
    ds_ptr data;
    ds_ptr next;
    ds_ptr prev;} Node;

typedef struct Link {
    ds_ptr item;
    ds_ptr next;} Link;

typedef struct Owner {
    u8 pad[0x5c];
    ds_ptr head;} Owner;

void func_02055210(ds_ptr pool, ds_ptr owner_va) {
    Owner *owner = DS_PTR(Owner, owner_va);
    ds_ptr link;
    ds_ptr last;
    s32 count;
    ds_ptr item;
    ds_ptr prev;
    ds_ptr next;

    last  = 0;
    count = 0;
    for (link = owner->head; link != 0u; link = DS_FIELD_R(ds_ptr, link, 4)) {
        item = DS_FIELD_R(ds_ptr, link, 0);
        prev = DS_FIELD_R(ds_ptr, item, 8);
        if ((prev & 0x80000000u) != 0u) {
            next = DS_FIELD_R(ds_ptr, item, 4);
            DS_FIELD_W(ds_ptr, prev & ~0x80000000u, 0, next);
            if (next != 0u) {
                DS_FIELD_W(ds_ptr, next, 8, prev);
            }
        } else {
            if (prev != 0u) {
                DS_FIELD_W(ds_ptr, prev, 4, DS_FIELD_R(ds_ptr, item, 4));
            }
            next = DS_FIELD_R(ds_ptr, item, 4);
            if (next != 0u) {
                DS_FIELD_W(ds_ptr, next, 8, prev);
            }
        }
        func_0205e068(pool, item);
        last = link;
        count++;
    }
    if (owner->head != 0u) {
        func_0205e084(pool, (s32)owner->head, last, count);
        owner->head = 0;
    }
}
