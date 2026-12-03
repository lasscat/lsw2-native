/* Converted from lsw2-cpp (func_02055854) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Node {
    ds_ptr data;
    ds_ptr next;
    ds_ptr prev;} Node;

void func_02055854(ds_ptr arg0, ds_ptr arg1) {
    Node *node;
    Node *item;
    Node *last;
    s32 count;
    Node *prev;
    Node *next;

    last  = NULL;
    count = 0;
    for (node = DS_FIELD_R(ds_ptr, arg1, 0x28); node != NULL; node = node->next) {
        item = node->data;
        prev = item->prev;
        if ((u32) prev & 0x80000000) {
            next                                 = item->next;
            *(Node **) ((u32) prev & 0x7FFFFFFF) = next;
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
        func_0205e068(arg0, item);
        last = node;
        count++;
    }
    if (DS_FIELD_R(ds_ptr, arg1, 0x28) != NULL) {
        func_0205e084(arg0, (s32) DS_FIELD_R(ds_ptr, arg1, 0x28), last, count);
        DS_FIELD_W(ds_ptr, arg1, 0x28, NULL);
    }
}
