/* Converted from lsw2-cpp (func_0205b174) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Node {
    ds_ptr left;
    ds_ptr right;
    u32 pad;
    u16 key;} Node;

s32 func_0205b174(ds_ptr parent_va, ds_ptr key_va, ds_ptr out_va, ds_ptr flag1_va, ds_ptr flag2_va) {
    Node *parent = (parent_va != 0u) ? DS_PTR(Node, parent_va) : NULL;
    u16 *key = (key_va != 0u) ? DS_PTR(u16, key_va) : NULL;
    Node *out = (out_va != 0u) ? DS_PTR(Node, out_va) : NULL;
    u8 *flag1 = (flag1_va != 0u) ? DS_PTR(u8, flag1_va) : NULL;
    u8 *flag2 = (flag2_va != 0u) ? DS_PTR(u8, flag2_va) : NULL;
    Node *cur;
    s32 ret;

    *out   = 0;
    cur    = parent->right;
    ret    = (s32) &parent->right;
    *flag1 = 1;
    *flag2 = 1;
    if (cur != 0) {
        do {
            ret = (s32) cur;
            if (*key < cur->key) {
                cur    = cur->left;
                *flag1 = 1;
            } else {
                *out   = cur;
                cur    = cur->right;
                *flag1 = 0;
                *flag2 = 0;
            }
        } while (cur != 0);
    }
    return ret;
}
