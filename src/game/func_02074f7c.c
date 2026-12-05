/* Converted from lsw2-cpp (func_02074f7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Node Node;
typedef struct Node {
    u8 pad0[0x28];
    s32 key;
    u8 pad2c[8];
    ds_ptr prev;
    ds_ptr next;} Node;

/* Insert n into the list at *head, kept in ascending key order: n goes in
 * front of the first node whose key is >= n->key, else at the tail.
 * head_va is the DS address of the single head-link word. */
void func_02074f7c(ds_ptr head_va, ds_ptr n_va) {
    ds_ptr cur = DS_FIELD_R(ds_ptr, head_va, 0);
    if (cur == 0u) {
        DS_FIELD_W(ds_ptr, n_va, 0x38, 0u);
        DS_FIELD_W(ds_ptr, n_va, 0x34, 0u);
        DS_FIELD_W(ds_ptr, head_va, 0, n_va);
        return;
    }
    while (1) {
        if (DS_FIELD_R(s32, n_va, 0x28) <= DS_FIELD_R(s32, cur, 0x28)) {
            DS_FIELD_W(ds_ptr, n_va, 0x38, cur);
            DS_FIELD_W(ds_ptr, n_va, 0x34, DS_FIELD_R(ds_ptr, cur, 0x34));
            DS_FIELD_W(ds_ptr, cur, 0x34, n_va);
            if (DS_FIELD_R(ds_ptr, n_va, 0x34) != 0u) {
                DS_FIELD_W(ds_ptr, DS_FIELD_R(ds_ptr, n_va, 0x34), 0x38, n_va);
            } else {
                DS_FIELD_W(ds_ptr, head_va, 0, n_va);
            }
            return;
        }
        if (DS_FIELD_R(ds_ptr, cur, 0x38) == 0u) {
            DS_FIELD_W(ds_ptr, n_va, 0x34, cur);
            DS_FIELD_W(ds_ptr, n_va, 0x38, 0u);
            DS_FIELD_W(ds_ptr, cur, 0x38, n_va);
            return;
        }
        cur = DS_FIELD_R(ds_ptr, cur, 0x38);
    }
}
