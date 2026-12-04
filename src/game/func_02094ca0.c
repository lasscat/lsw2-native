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
    u8 b25;
} Ent;
typedef struct Node {
    ds_ptr ent;
    ds_ptr next;
} Node;
typedef struct {
    s32 m[12];
} Blk;
typedef struct {
    Blk e[2];
} BlkPair;

typedef struct {
    u8 pad[0x4c];
    ds_ptr slot[8];
} Glob;

void func_02094ca0(ds_ptr self) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr tbl_va;
    ds_ptr node_va;
    u32 i;

    if (DS_FIELD_R(u16, self, 0x7c) != 0) {
        func_0209468c(self, 0);
    }
    if (DS_FIELD_R(u16, self, 0xc) == 0) {
        ds_stack_restore(sp_mark);
        return;
    }
    if (DS_GLOBAL(u32, data_027e02a8) & 0x40u) {
        for (i = 0; i < (u32) func_02073034(); i++) {
            ds_ptr p = DS_GLOBAL(Glob, data_0210930c).slot[i];
            if (p != 0u) {
                func_02095240(self, p);
            }
        }
    } else {
        u8 slot_idx = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a);
        func_02095240(self, DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), (u32) slot_idx * 4u));
    }
    if (DS_FIELD_R(u16, self, 0x44) != 0) {
        func_020953b0(self);
    }
    func_02095854(self);
    tbl_va                   = ds_stack_alloc((u32) sizeof(BlkPair));
    *DS_PTR(BlkPair, tbl_va) = DS_GLOBAL(BlkPair, data_020f6a84);
    node_va                  = DS_FIELD_R(ds_ptr, self, 4);
    if (node_va == 0u) {
        ds_stack_restore(sp_mark);
        return;
    }
    do {
        s32 alive;
        Node *node    = DS_PTR(Node, node_va);
        ds_ptr e_va   = node->ent;
        Ent *e        = DS_PTR(Ent, e_va);
        ds_ptr cur_va = node_va;

        func_02094eb0(self, e_va);
        if (e->b25 == 0) {
            e->b25 = 2;
            e->b24 = (u8) (e->b24 + 1u);
            if (e->b24 >= DS_FIELD_R(u8, self + (u32) e->b23, 0xf2)) {
                e->b24 = 0;
            }
        } else {
            e->b25 = (u8) (e->b25 - 1u);
        }
        alive = 1;
        if ((DS_GLOBAL(u32, data_027e02a8) & 3u) == 0u && (e->flags & 8u)) {
            e->b22 = (u8) (e->b22 - 1u);
            if (e->b22 == 0) {
                node_va = node->next;
                func_0205d4c8(self, cur_va);
                if (e_va != 0u) {
                    func_0205e84c((s32) e_va);
                }
                alive = 0;
            }
        }
        if (alive) {
            s32 idx = 0;
            u32 off = ((u32) (u16) DS_FIELD_R(u32, self, 0xb0)) << 3;
            s32 k   = e->b23;
            if (k == 3) {
                idx++;
                off += 0x1000u;
            }
            func_02095920(self, e_va, tbl_va + (u32) idx * 0x30u, off,
                          ((u32) (u16) DS_FIELD_R(u32, self, 0xb8u + (u32) k * 16u)) << 3);
            node_va = DS_PTR(Node, node_va)->next;
        }
    } while (node_va != 0u);
    ds_stack_restore(sp_mark);
}
