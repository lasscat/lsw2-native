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
    int i;
    for (i = 0; i < (int) DS_FIELD_R(u8, self_va, 0x230); i++) {
        ds_ptr entry = (ds_ptr) ((u32) self_va + 0x220u + (u32) i * 8u);
        ds_ptr p;
        ds_ptr prev;
        ds_ptr a = DS_FIELD_R(ds_ptr, entry, 0x0);
        ds_ptr n = a;
        if (a != 0u) {
            n = (ds_ptr) ((u32) a - 4u);
        }
        if (n == 0u) {
            continue;
        }
        if (a != 0u) {
            a = (ds_ptr) ((u32) a - 4u);
        }
        DS_FIELD_W(u32, a, 0x8, DS_FIELD_R(u32, a, 0x8) | 2u);
        prev = 0u;
        p = DS_FIELD_R(ds_ptr, entry, 0x0);
        if (p != 0u) {
            while (DS_FIELD_R(ds_ptr, p, 0x0) != entry) {
                p = (ds_ptr) ((u32) DS_FIELD_R(ds_ptr, p, 0x0) + 4u);
                prev = 0u;
            }
            DS_FIELD_W(ds_ptr, p, 0x0, DS_FIELD_R(ds_ptr, entry, 0x4));
        }
        if (prev != 0u) {
            DS_FIELD_W(ds_ptr, entry, 0x0, prev);
            DS_FIELD_W(ds_ptr, entry, 0x4, DS_FIELD_R(ds_ptr, prev, 0x0));
            DS_FIELD_W(ds_ptr, prev, 0x0, entry);
        } else {
            DS_FIELD_W(ds_ptr, entry, 0x0, 0u);
            DS_FIELD_W(ds_ptr, entry, 0x4, 0u);
        }
    }
}
