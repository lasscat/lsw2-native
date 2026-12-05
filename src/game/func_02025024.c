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

/* Owner.count lives at byte 0x230; Owner.entries[i] at 0x220 + i*8 with the
 * two ds_ptr words first/next at +0x220/+0x224. All link pointers are 32-bit
 * DS addresses; the search walks the word that points back at entries[i]. */
void func_02025024(ds_ptr self_va, ds_ptr arg1_va) {
    int i;
    for (i = 0; i < (int) DS_FIELD_R(u8, self_va, 0x230); i++) {
        ds_ptr entry = (ds_ptr) ((u32) self_va + 0x220u + (u32) i * 8u);
        ds_ptr p;
        ds_ptr n;
        ds_ptr a = DS_FIELD_R(ds_ptr, entry, 0x0);
        ds_ptr arg1 = arg1_va;
        n = a;
        if (a != 0u) {
            n = (ds_ptr) ((u32) a - 4u);
        }
        if (n != 0u) {
            continue;
        }
        if (arg1 != 0u) {
            arg1 = (ds_ptr) ((u32) arg1 + 4u);
        }
        if (a != 0u) {
            p = DS_FIELD_R(ds_ptr, entry, 0x0); // FAKE: volatile cast forces reload of first
            while (DS_FIELD_R(ds_ptr, p, 0x0) != entry) {
                p = (ds_ptr) ((u32) DS_FIELD_R(ds_ptr, p, 0x0) + 4u);
            }
            DS_FIELD_W(ds_ptr, p, 0x0, DS_FIELD_R(ds_ptr, entry, 0x4));
        }
        if (arg1 != 0u) {
            DS_FIELD_W(ds_ptr, entry, 0x0, arg1);
            DS_FIELD_W(ds_ptr, entry, 0x4, DS_FIELD_R(ds_ptr, arg1, 0x0));
            DS_FIELD_W(ds_ptr, arg1, 0x0, entry);
        } else {
            DS_FIELD_W(ds_ptr, entry, 0x0, 0u);
            DS_FIELD_W(ds_ptr, entry, 0x4, 0u);
        }
        return;
    }
}
