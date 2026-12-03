/* Converted from lsw2-cpp (func_0200b328) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} WordArg;

typedef struct Node Node;
typedef struct Node {
    ds_ptr next;
    ds_ptr prev;
    u32 flags;} Node;

typedef struct {
    ds_ptr head;
    ds_ptr tail;} Link;

typedef struct {
    u8 pad[0xd8];
    Link links[4];
    u16 f0f0;
    u8 f0f2;
    u8 f0f3;
    u8 f0f4;
    u8 f0f5;
    u8 f0f6;
    u8 pad2[2];
    ds_ptr f0d4;} Obj;

void func_0200b328(ds_ptr r10_va) {
    Obj *r10 = (r10_va != 0u) ? DS_PTR(Obj, r10_va) : NULL;
    u32 stack[0x2a];
    s32 *sp2c = (s32 *)(stack + 11);
    u32 *sp10 = (u32 *)(stack + 4);
    u16 r1 = r10->f0f0;
    s32 r0 = 0x12c000;
    s32 r9;
    Node *r7;
    s32 r6;
    s32 r8;
    Node *node;
    Node *n;
    Node *p;
    Node *cur;
    Link *l;
    Link *lcur;
    u32 *tab;
    u8 *cnt;
    
    *sp2c = r0;
    *sp10 = 1;
    if (r1 != 0) {
        r10->f0f0 = r1 - 1;
    }
    if ((s8)r10->f0f4 <= 0) {
        goto loc_1fc;
    }
    r9 = 0;
    r7 = (Node *)((u8 *)r10 + 0xd8);
    while (r9 < (s8)r10->f0f4) {
        l = &r10->links[r9];
        node = l->head;
        if (node == NULL) {
            goto loc_1e8;
        }
        n = (Node *)((u8 *)node - 4);
        if (n == NULL) {
            goto loc_1e8;
        }
        if (n->flags & 2) {
            goto loc_e0;
        }
        p = node;
        if (p->next == r7) {
            l->head = p->next->next;
            l->tail = p->next;
            p->next->next = r7;
            goto loc_1e8;
        }
        cur = p->next;
        while (cur->next != r7) {
            cur = cur->next;
        }
        l->head = cur->next->next;
        l->tail = cur->next;
        cur->next->next = r7;
        goto loc_1e8;
        
loc_e0:
        r6 = 1;
        r8 = 0;
        tab = (u32 *)(DS_ADDR(data_0210930c) + 0x4c);
        cnt = DS_ADDR(data_021027f8) + 0x29;
        lcur = &r10->links[r9];
        while (r8 < *cnt) {
            Node *node2 = lcur->head;
            Node *n2 = NULL;
            if (node2 != NULL) {
                n2 = (Node *)((u8 *)node2 - 4);
            }
            if (n2 == NULL) {
                break;
            }
            {
                WordArg w;
                w.v = *sp2c;
                if (func_0200aef8((void *)((u8 *)n2 + 0xb0), (void *)(tab[r8] + 0xb0), w) != 0) {
                    r6 = 0;
                }
            }
            r8++;
        }
        if (r6 == 0) {
            *sp10 = 0;
            goto loc_1e8;
        }
        {
            Node *tmp = lcur->head;
            if (tmp != NULL) {
                Node *tmp2 = (Node *)((u8 *)tmp - 4);
                if (tmp2 != NULL) {
                    tmp2->flags |= 2;
                }
            }
        }
        p = lcur->head;
        if (p == NULL) {
            lcur->head = NULL;
            lcur->tail = NULL;
            goto loc_1e8;
        }
        if (p->next == r7) {
            lcur->head = p->next->next;
            lcur->tail = p->next;
            p->next->next = r7;
            goto loc_1e8;
        }
        cur = p->next;
        while (cur->next != r7) {
            cur = cur->next;
        }
        lcur->head = cur->next->next;
        lcur->tail = cur->next;
        cur->next->next = r7;
        goto loc_1e8;
        
loc_1e8:
        r9++;
        r7 = (Node *)((u8 *)r7 + 8);
    }
    
loc_1fc:
    if (*sp10 != 0) {
        goto loc_220;
    } else {
        if (r10->f0f0 < 0x1e) {
            r10->f0f0 = 0x1e;
        }
        return;
    }
    
loc_220:
    if (r10->f0f6 == 0) {
        return;
    }
    {
        void *t = r10->f0d4;
        if (t != NULL) {
            ((u32 *)t)[2] |= 2;
            r10->f0d4 = NULL;
        }
    }
    if (r10->f0f0 == 0) {
        r10->f0f0 = 0x12c;
        return;
    }
    return;
}
