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
 * front of the first node whose key is >= n->key, else at the tail. */
void func_02074f7c(ds_ptr head_va, ds_ptr n_va) {
    Node *head = (head_va != 0u) ? DS_PTR(Node, head_va) : NULL;
    Node *n = (n_va != 0u) ? DS_PTR(Node, n_va) : NULL;
    Node *cur = *head;
    if (cur == NULL) {
        n->next = NULL;
        n->prev = NULL;
        *head   = n;
        return;
    }
    while (1) {
        if (n->key <= cur->key) {
            n->next   = cur;
            n->prev   = cur->prev;
            cur->prev = n;
            if (n->prev != NULL) {
                n->prev->next = n;
            } else {
                *head = n;
            }
            return;
        }
        if (cur->next == NULL) {
            n->prev   = cur;
            n->next   = NULL;
            cur->next = n;
            return;
        }
        cur = cur->next;
    }
}
