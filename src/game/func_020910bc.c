/* Converted from lsw2-cpp (func_020910bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020910bc (596 bytes).
 * Builds the node list of the object at self->0x3c from the groups owned by self->0x68:
 *   1. sum the entry counts of every group and reserve that many (+1) slots in a newly
 *      allocated vector (func_02093d88 grows the vector's buffer);
 *   2. reset the record table at self+0x61c (func_02095f28);
 *   3. for every entry: allocate a 0x3c-byte node at the entry's s16 position converted
 *      to 20.12 fixed point, append (base + offset, table byte) pairs taken from the entry and the
 *      byte table DS_ADDR(data_020f50dc), add records to the self+0x61c table for non-zero entry
 *      bytes, then store the node at running index base + j (func_02075064).
 */
enum {
    FX_SHIFT        = 12,
    VEC_ALLOC_SIZE  = 0x14,
    NODE_ALLOC_SIZE = 0x3c,
    TABLE_OFFSET    = 0x61c,
    NO_SLOT         = 0xff,
    IDX_COUNT       = 4,
    SUB_COUNT       = 3,
};

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    s32 v;} Fx;

typedef struct {
    ds_ptr data;
    u32 size;
    u32 capacity;
    u32 pad;
    u32 extra;} Vec;

typedef struct {
    s16 x, y, z;
    u8 count;
    u8 scale;
    u8 flag;
    u8 idx[4];
    u8 sub[3];
    u8 off[4];} Entry;

typedef struct {
    u8 a;
    u8 b;} Pair;

typedef struct {
    u8 n;
    Pair p[1];} Obj;

typedef struct {
    u8 pad[8];
    u8 n;} Item;

void func_020910bc(ds_ptr self) {
    u32 group_count;
    u32 entry_total;
    s32 group_va;
    u32 i;
    u32 base;
    ds_ptr vec_va;
    ds_ptr pos_mark;
    ds_ptr pos_va;
    Vec3 *pos;

    group_count = func_02090708(DS_FIELD_R(ds_ptr, self, 0x68));
    if (group_count == 0u) {
        return;
    }
    entry_total = 0;
    for (i = 0; i < group_count; i++) {
        group_va = func_02090718(DS_FIELD_R(ds_ptr, self, 0x68), (s32)i);
        entry_total += DS_FIELD_R(u8, group_va, 8);
    }
    vec_va = func_0205e80c(VEC_ALLOC_SIZE, 3, 4);
    if (vec_va != 0u) {
        Vec *vec = DS_PTR(Vec, vec_va);
        vec->data     = 0;
        vec->size     = 0;
        vec->capacity = 0;
        vec->extra    = 0;
    }
    DS_FIELD_W(ds_ptr, self, 0x3c, vec_va);
    if (entry_total + 1u > DS_FIELD_R(u32, vec_va, 8)) {
        func_02093d88(vec_va, entry_total + 1u);
    }
    func_02095f28((s32)((u32)self + (u32)TABLE_OFFSET));
    base = 0;
    pos_mark = ds_stack_mark();
    pos_va = ds_stack_alloc((u32)sizeof(Vec3));
    pos = DS_PTR(Vec3, pos_va);
    for (i = 0; i < group_count; i++) {
        u32 j;
        group_va = func_02090718(DS_FIELD_R(ds_ptr, self, 0x68), (s32)i);
        for (j = 0; j < DS_FIELD_R(u8, group_va, 8); j++) {
            ds_ptr entry_va = (ds_ptr)func_02067b7c((ds_ptr)group_va, j);
            Entry *entry = DS_PTR(Entry, entry_va);
            u32 k;
            ds_ptr node_va;
            Obj *node;

            {
                s32 z = entry->z << FX_SHIFT;
                s32 y = entry->y << FX_SHIFT;
                s32 x = entry->x << FX_SHIFT;
                pos->x = x;
                pos->y = y;
                pos->z = z;
            }
            node_va = func_0205e80c(NODE_ALLOC_SIZE, 3, 4);
            if (node_va != 0u) {
                Fx s;
                s.v  = entry->scale << FX_SHIFT;
                func_02074c3c(node_va, pos_va, s.v);
            }
            node = DS_PTR(Obj, node_va);
            if (entry->flag != 0) {
                func_02095fc4((s32)((u32)self + (u32)TABLE_OFFSET), entry->flag, (s32)j, NO_SLOT);
            }
            for (k = 0; k < entry->count; k++) {
                u32 t = 0;
                u8 c;
                if (k < IDX_COUNT) {
                    t = entry->idx[k];
                }
                c                  = DS_FIELD_R(u8, DS_ADDR(data_020f50dc), (u32)t);
                node->p[node->n].a = base + entry->off[k];
                node->p[node->n].b = c;
                node->n++;
                if (k < SUB_COUNT && entry->sub[k] != 0) {
                    func_02095fc4((s32)((u32)self + (u32)TABLE_OFFSET), entry->sub[k], (s32)j, (s32)k);
                }
            }
            func_02075064(DS_FIELD_R(ds_ptr, self, 0x3c), node_va, base + j);
        }
        base += DS_FIELD_R(u8, group_va, 8);
    }
    ds_stack_restore(pos_mark);
}
