/* Converted from lsw2-cpp (func_0208dd40) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Builds a text line in dst from up to five u16 codes: each code (0xfa =
 * empty) becomes an item whose id comes from func_0208dc48 and whose info
 * bytes come from func_0208dd20; items are kept in a sorted list object
 * (same list class as func_0208e0cc), then their names are appended. */

typedef struct Item {
    s16 id;
    ds_ptr info;} Item;

typedef struct Node {
    ds_ptr item;
    ds_ptr next;
    ds_ptr prev;} Node;

/* Lowered decl-only C++ vtable class ListE0CC to DS_VCALL */

typedef struct Pair { s8 c[2]; } Pair;

void func_0208dd40(ds_ptr codes_va, ds_ptr dst_va, u32 size) {
    u16 *codes = (codes_va != 0u) ? DS_PTR(u16, codes_va) : NULL;
    s8 *dst = (dst_va != 0u) ? DS_PTR(s8, dst_va) : NULL;
    Pair *sep;
    u32 list[14];
    Item *item;
    u32 used;
    u8 i;
    Node *node;
    s32 len;
    s8 *name;
    Item *it;
    Node *n;

    func_0205e624(dst, 0, size);
    func_0205d6f8(list, 10);
    item = 0;
    used = 0;
    for (i = 0; i < 5; i = (u8)(i + 1)) {
        if (codes[i] == 0xfa) {
            continue;
        }
        if (item != 0 && used == 0) {
            func_0205e84c(item);
        } else {
            used = 0;
        }
        item = func_0205e80c(8, 3, 4);
        item->info = func_0208dd20(codes[i]);
        item->id = func_0208dc48(codes[i]);
        if (item->id == 0x163) {
            continue;
        }
        if (((Node *)list[1]) == 0) {
            ((ds_ptr)list)->append(item);
            used = 1;
            continue;
        }
        node = ((Node *)list[1]);
        while (node != 0) {
            Item *cur = node->item;
            Node *next = node->next;
            Item *nextItem = next != 0 ? next->item : 0;
            Node *prev = node->prev;
            Item *prevItem = prev != 0 ? prev->item : 0;

            if (cur->id == item->id) {
                break;
            }
            if (nextItem != 0 && nextItem->id == item->id) {
                break;
            }
            if ((cur->info[0] > item->info[0] && (prevItem == 0 || prevItem->info[0] < item->info[0])) ||
                (prevItem != 0 && prevItem->info[0] == item->info[0] && cur->info[0] > item->info[0] && item->info[1] == 3) ||
                (cur->info[0] == item->info[0] && item->info[1] == 0)) {
                if (prevItem == 0) {
                    ((ds_ptr)list)->prepend(item);
                } else {
                    func_0208e0cc(item, node, (ds_ptr)list);
                }
                used = 1;
                break;
            }
            if ((nextItem == 0 && item->info[1] == 3) || (nextItem == 0 && cur->info[0] < item->info[0])) {
                if (nextItem == 0) {
                    ((ds_ptr)list)->append(item);
                } else {
                    func_0208e0cc(item, next, (ds_ptr)list);
                }
                used = 1;
                break;
            }
            if (cur->info[0] == item->info[0] && item->info[1] == 2) {
                node->item = item;
                func_0205e84c(cur);
                used = 1;
                break;
            }
            if (cur->info[0] == item->info[0] && item->info[1] == 1) {
                break;
            }
            node = next;
        }
    }
    if (used == 0) {
        func_0205e84c(item);
    }
    n = ((Node *)list[1]);
    if (n != 0) {
        sep = DS_ADDR(data_020ff4f8); // FAKE: separator address held in a local
        do {
            it = n->item;
            name = func_02066708(it->id);

            if (it->info[2] == 2) {
                if (dst[func_020e0db0(dst) - 1] == ' ') {
                    dst[func_020e0db0(dst) - 1] = 0;
                }
            }
            ds_strcpy((char *)(dst + func_020e0db0(dst)), (const char *)name);
            if (it->info[2] == 1 || it->info[2] == 2) {
                *(Pair *)(dst + func_020e0db0(dst)) = *sep;
            }
            func_0205e84c(it);
            n = n->next;
        } while (n != 0);
    }
    len = func_020e0db0(dst);
    if (len > 0) {
        len--;
        if (dst[len] == ' ' || dst[len] == '-') {
            dst[len] = 0;
        }
    }
    func_0205d72c(list);
}
