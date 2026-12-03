/* Converted from lsw2-cpp (func_020612d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Coordinator seed (class/slot design only; the worker iterates on statement shape).
// Layout follows the verified sibling src/auto/func_02061194.cpp: sub-object at 0x38 with its
// own vtable (declaration only; the ROM keeps the real vtable) and a list at 0x3c.

class EntryA {
public:
    s32 pad0[2];
    s32 key2; // 0x08
    u16 key1; // 0x0c
};

class EntryB {
public:
    s32 key1; // 0x00
    s32 key2; // 0x04
};

class LinkA {
public:
    EntryA *data; // 0x00
    LinkA *next;  // 0x04
    LinkA *prev;  // 0x08
};

class LinkB {
public:
    EntryB *data; // 0x00
    LinkB *next;  // 0x04
    LinkB *prev;  // 0x08
};

/* Lowered decl-only C++ vtable class Sink to DS_VCALL */

typedef struct Owner {
    ds_ptr vtable;
    ds_ptr listA;
    u8 pad[0x30];
    Sink sink;
    ds_ptr listB;} Owner;

void func_020612d4(ds_ptr arg0, s32 arg1, s32 arg2) {
    LinkA *a;
    EntryB *e;
    LinkB *next;
    LinkB *b;
    s32 removed;
    s32 found;

    a = arg0->listA;
    while (a != NULL) {
        s32 removed = 0;
        EntryA *e   = a->data;
        if (e->key1 == arg1 && e->key2 == arg2) {
            LinkA *next = a->prev;
            if (next == NULL) {
                next    = a->next;
                removed = 1;
            }
            if (e != NULL) {
                func_02062048(e);
                func_0205e84c(e);
            }
            a = next;
        }
        if (a != NULL && removed == 0) {
            a = a->next;
        }
    }

    found = 0;
    b     = arg0->listB;
    while (b != NULL) {
        e       = b->data;
        removed = 0;
        if (e->key1 == arg1 && e->key2 == arg2 && found == 0) {
            func_0205ab6c((u16) e->key1);
            next = b->prev;
            if (next == NULL) {
                next    = b->next;
                removed = 1;
            }
            arg0->sink.handle(b->data);
            func_0205e84c(e);
            found = 1;
            b     = next;
        }
        if (b != NULL && removed == 0) {
            b = b->next;
        }
    }
}
