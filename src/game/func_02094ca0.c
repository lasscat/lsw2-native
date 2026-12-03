/* Converted from lsw2-cpp (func_02094ca0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Ent Ent;
typedef struct Node Node;
typedef struct Ent {
    u8 pad0[0x20];
    u16 flags;
    u8 b22;
    u8 b23;
    u8 b24;
    u8 b25;} Ent;
typedef struct Node {
    ds_ptr ent;
    ds_ptr next;} Node;
typedef struct {
    s32 m[12];} Blk;
typedef struct {
    Blk e[2];} BlkPair;

typedef struct {
    u8 pad[0x4c];
    ds_ptr slot[8];} Glob;

void func_02094ca0(ds_ptr self) {
    BlkPair tbl;
    Ent *e;
    Node *node;
    u32 i;
    Node *cur;

    if (DS_FIELD_R(u16, self, 0x7c) != 0) {
        func_0209468c(self, 0);
    }
    if (DS_FIELD_R(u16, self, 0xc) == 0) {
        return;
    }
    if (DS_GLOBAL(u32, data_027e02a8) & 0x40) {
        for (i = 0; i < func_02073034(); i++) {
            void *p = DS_GLOBAL(Glob, data_0210930c).slot[i];
            if (p != 0) {
                func_02095240(self, p);
            }
        }
    } else {
        func_02095240(self, DS_ADDR(data_02109358)[DS_ADDR(data_021027f8)[0x2a]]);
    }
    if (DS_FIELD_R(u16, self, 0x44) != 0) {
        func_020953b0(self);
    }
    func_02095854(self);
    tbl  = DS_GLOBAL(BlkPair, data_020f6a84);
    node = DS_FIELD_R(ds_ptr, self, 4);
    if (node == 0) {
        return;
    }
    do {
        s32 alive;
        e   = node->ent;
        cur = node;
        func_02094eb0(self, e);
        if (e->b25 == 0) {
            e->b25 = 2;
            e->b24 = e->b24 + 1;
            if (e->b24 >= DS_FIELD_R(u8, self + e->b23, 0xf2)) {
                e->b24 = 0;
            }
        } else {
            e->b25 = e->b25 - 1;
        }
        alive = 1;
        if ((DS_GLOBAL(u32, data_027e02a8) & 3) == 0 && (e->flags & 8)) {
            e->b22 = e->b22 - 1;
            if (e->b22 == 0) {
                node = node->next;
                func_0205d4c8(self, cur);
                if (e != 0) {
                    func_0205e84c(e);
                }
                alive = 0;
            }
        }
        if (alive) {
            s32 idx = 0;
            u32 off = ((u16) DS_FIELD_R(u32, self, 0xb0)) << 3;
            s32 k   = e->b23;
            if (k == 3) {
                idx++;
                off += 0x1000;
            }
            func_02095920(self, e, &tbl.e[idx], off, ((u16) DS_FIELD_R(u32, self, 0xb8 + k * 16)) << 3);
            node = node->next;
        }
    } while (node != 0);
}
