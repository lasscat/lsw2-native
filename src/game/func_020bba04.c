/* Converted from lsw2-cpp (func_020bba04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u32 f0;
    u32 f4;} Node;

void func_020bba04(ds_ptr head_va) {
    u32 *head = (head_va != 0u) ? DS_PTR(u32, head_va) : NULL;
    Node *p;
    Node *q;
    Node *cur = (Node *) head[0];
    u32 zero  = 0;
    if (cur == NULL) {
        return;
    }
    do {
        p = (Node *) cur->f0;
        if (p != NULL) {
            q = (Node *) p->f0;
            if (q != cur) {
                do {
                    p = (Node *) &q->f4;
                    q = (Node *) q->f4;
                } while (q != cur);
            }
            p->f0 = cur->f4;
        }
        cur->f0 = zero;
        cur->f4 = zero;
        cur     = (Node *) head[0];
    } while (cur != NULL);
}
