/* Converted from lsw2-cpp (func_02055854) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Node {
    ds_ptr data;
    ds_ptr next;
    ds_ptr prev;} Node;

void func_02055854(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr node;
    ds_ptr item;
    ds_ptr last;
    s32 count;
    ds_ptr prev;
    ds_ptr next;

    last  = 0;
    count = 0;
    for (node = DS_FIELD_R(ds_ptr, arg1, 0x28); node != 0u; node = DS_FIELD_R(ds_ptr, node, 4)) {
        item = DS_FIELD_R(ds_ptr, node, 0);
        prev = DS_FIELD_R(ds_ptr, item, 8);
        if ((prev & 0x80000000u) != 0u) {
            next                              = DS_FIELD_R(ds_ptr, item, 4);
            DS_FIELD_W(ds_ptr, prev & 0x7FFFFFFFu, 0, next);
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
        func_0205e068(arg0, item);
        last = node;
        count++;
    }
    if (DS_FIELD_R(ds_ptr, arg1, 0x28) != 0u) {
        func_0205e084(arg0, (s32) DS_FIELD_R(ds_ptr, arg1, 0x28), last, count);
        DS_FIELD_W(ds_ptr, arg1, 0x28, 0);
    }
}
