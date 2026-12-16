/* Converted from lsw2-cpp (func_0208dd40) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"
#include <string.h>

/* Builds a text line in dst from up to five u16 codes: each code (0xfa =
 * empty) becomes an item whose id comes from func_0208dc48 and whose info
 * bytes come from func_0208dd20; items are kept in a sorted list object
 * (same list class as func_0208e0cc), then their names are appended. */

typedef struct Item {
    s16 id;
    ds_ptr info;
} Item;

typedef struct Node {
    ds_ptr item;
    ds_ptr next;
    ds_ptr prev;
} Node;

typedef void (*ListAddFn)(ds_ptr self, ds_ptr item);

/* Offsets inside the list object allocated by func_0205d6f8. */
enum {
    LIST_VPTR_OFF = 0,
    LIST_HEAD_OFF = 4
};

void func_0208dd40(ds_ptr codes_va, ds_ptr dst_va, u32 size) {
    const u16 *codes = DS_PTR(const u16, codes_va);
    s8 *dst = DS_PTR(s8, dst_va);
    const u8 *sep;
    ds_ptr sep_va;
    ds_ptr mark;
    ds_ptr list_va;
    ds_ptr item_va;
    ds_ptr node_va;
    ds_ptr next_va;
    ds_ptr prev_va;
    ds_ptr cur_va;
    ds_ptr next_item_va;
    ds_ptr prev_item_va;
    Item *item;
    Item *cur;
    Item *next_item;
    Item *prev_item;
    Item *it;
    Node *node;
    Node *next;
    Node *prev;
    const u8 *info;
    const u8 *cur_info;
    const u8 *prev_info;
    ds_ptr name;
    u32 used;
    u8 i;
    s32 len;

    mark = ds_stack_mark();
    list_va = ds_stack_alloc((u32) (sizeof(u32) * 14));
    func_0205e624(dst_va, 0, size);
    func_0205d6f8(list_va, 10);
    item_va = 0u;
    used = 0;

    for (i = 0; i < 5; i = (u8) (i + 1)) {
        if (codes[i] == 0xfa) {
            continue;
        }
        if (item_va != 0u && used == 0) {
            func_0205e84c((s32) item_va);
        } else {
            used = 0;
        }
        item_va = func_0205e80c(8, 3, 4);
        item = DS_PTR(Item, item_va);
        item->info = func_0208dd20(codes[i]);
        item->id = func_0208dc48(codes[i]);
        if (item->id == 0x163) {
            continue;
        }
        node_va = DS_FIELD_R(ds_ptr, list_va, LIST_HEAD_OFF);
        if (node_va == 0u) {
            DS_VCALL(list_va, 8, ListAddFn, list_va, item_va);
            used = 1;
            continue;
        }
        node = DS_PTR(Node, node_va);
        while (node_va != 0u) {
            cur_va = node->item;
            next_va = node->next;
            prev_va = node->prev;
            cur = DS_PTR(Item, cur_va);
            next = (next_va != 0u) ? DS_PTR(Node, next_va) : NULL;
            prev = (prev_va != 0u) ? DS_PTR(Node, prev_va) : NULL;
            next_item_va = (next != NULL) ? next->item : 0u;
            prev_item_va = (prev != NULL) ? prev->item : 0u;
            next_item = (next_item_va != 0u) ? DS_PTR(Item, next_item_va) : NULL;
            prev_item = (prev_item_va != 0u) ? DS_PTR(Item, prev_item_va) : NULL;
            info      = DS_PTR(const u8, item->info);
            cur_info  = DS_PTR(const u8, cur->info);
            prev_info = (prev_item != NULL) ? DS_PTR(const u8, prev_item->info) : NULL;

            if (cur->id == item->id) {
                break;
            }
            if (next_item != NULL && next_item->id == item->id) {
                break;
            }
            if ((cur_info[0] > info[0] &&
                 (prev_info == NULL || prev_info[0] < info[0])) ||
                (prev_info != NULL && prev_info[0] == info[0] &&
                 cur_info[0] > info[0] && info[1] == 3) ||
                (cur_info[0] == info[0] && info[1] == 0)) {
                if (prev_item == NULL) {
                    DS_VCALL(list_va, 16, ListAddFn, list_va, item_va);
                } else {
                    func_0208e0cc((u32) item_va, node_va, list_va);
                }
                used = 1;
                break;
            }
            if ((next_item == NULL && info[1] == 3) ||
                (next_item == NULL && cur_info[0] < info[0])) {
                if (next_item == NULL) {
                    DS_VCALL(list_va, 8, ListAddFn, list_va, item_va);
                } else {
                    func_0208e0cc((u32) item_va, next_va, list_va);
                }
                used = 1;
                break;
            }
            if (cur_info[0] == info[0] && info[1] == 2) {
                node->item = item_va;
                func_0205e84c((s32) cur_va);
                used = 1;
                break;
            }
            if (cur_info[0] == info[0] && info[1] == 1) {
                break;
            }
            node_va = next_va;
            node = next;
        }
    }
    if (used == 0) {
        func_0205e84c((s32) item_va);
    }
    node_va = DS_FIELD_R(ds_ptr, list_va, LIST_HEAD_OFF);
    if (node_va != 0u) {
        sep_va = DS_ADDR(data_020ff4f8);
        sep = DS_PTR(const u8, sep_va);
        do {
            Node *n = DS_PTR(Node, node_va);
            it = DS_PTR(Item, n->item);
            name = game_text_decode_string(it->id);

            if (DS_PTR(const u8, it->info)[2] == 2) {
                s32 end = func_020e0db0(dst_va);
                if (dst[end - 1] == ' ') {
                    dst[end - 1] = 0;
                }
            }
            strcpy((char *) (dst + func_020e0db0(dst_va)),
                   (const char *) DS_PTR(const u8, name));
            if (DS_PTR(const u8, it->info)[2] == 1 ||
                DS_PTR(const u8, it->info)[2] == 2) {
                u32 end = (u32) func_020e0db0(dst_va);
                dst[end] = (s8) sep[0];
                dst[end + 1] = (s8) sep[1];
            }
            func_0205e84c((s32) n->item);
            node_va = n->next;
        } while (node_va != 0u);
    }
    len = func_020e0db0(dst_va);
    if (len > 0) {
        len--;
        if (dst[len] == ' ' || dst[len] == '-') {
            dst[len] = 0;
        }
    }
    func_0205d72c(list_va);
    ds_stack_restore(mark);
}
