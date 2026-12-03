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
    Owner *owner = (owner_va != 0u) ? DS_PTR(Owner, owner_va) : NULL;
    Link *link;
    Link *last;
    s32 count;
    Node *item;
    Node *prev;
    Node *next;

    last  = NULL;
    count = 0;
    for (link = owner->head; link != NULL; link = link->next) {
        item = link->item;
        prev = item->prev;
        if ((u32) prev & 0x80000000) {
            next                                  = item->next;
            *(Node **) ((u32) prev & ~0x80000000) = next;
            if (next != NULL) {
                next->prev = item->prev;
            }
        } else {
            if (prev != NULL) {
                prev->next = item->next;
            }
            next = item->next;
            if (next != NULL) {
                next->prev = item->prev;
            }
        }
        func_0205e068(pool, item);
        last = link;
        count++;
    }
    if (owner->head != NULL) {
        func_0205e084(pool, owner->head, last, count);
        owner->head = NULL;
    }
}
