/* Converted from lsw2-cpp (func_0202d2bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Entry {
    ds_ptr obj;
    s32 dist;
} Entry;

/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

static inline s32 obj_kind(ds_ptr o_va, s32 flag) {
    s32 k = DS_VCALL(o_va, 0x44u, s32 (*)(ds_ptr), o_va);
    if ((u32)(k - 8) <= 1u) {
        if (flag != 0) {
            k = 2;
        }
    }
    return k;
}

u32 func_0202d2bc(ds_ptr arg0, ds_ptr self, ds_ptr out_va, u32 max) {
    Entry *out = (out_va != 0u) ? DS_PTR(Entry, out_va) : NULL;
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr tmp_va = ds_stack_alloc(4u);
    ds_ptr dist_va = ds_stack_alloc(4u);
    ds_ptr work_va = ds_stack_alloc(32u);
    u32 count;
    ds_ptr node_va;
    ds_ptr obj;
    s32 flag;
    s32 radius;
    s32 kind;
    ds_ptr st;
    ds_ptr info;

    DS_FIELD_W(u8, arg0, 3u, 3u);
    info = DS_FIELD_R(ds_ptr, self, 0x5fcu);
    radius = 0x64000;
    if (info != 0u) {
        func_0202cc14(tmp_va, info);
        radius = DS_FIELD_R(s32, tmp_va, 0u);
    }
    st = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u);
    flag = 0;
    DS_FIELD_W(s32, dist_va, 0u, 0);
    if (DS_FIELD_R(u8, st, 0x47au) == 0x10u) {
        flag = 1;
    }
    kind = obj_kind(self, flag);
    count = 0u;
    for (node_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_027e0308), 4u); node_va != 0u;
         node_va = DS_FIELD_R(ds_ptr, node_va, 4u)) {
        obj = DS_FIELD_R(ds_ptr, node_va, 0u);
        if (self == obj) {
            continue;
        }
        if ((DS_FIELD_R(u32, obj, 8u) & 0x100803u) != 0x100001u) {
            continue;
        }
        if (func_0202d7f8(self, kind, obj, obj_kind(obj, flag)) == 0) {
            continue;
        }
        if (func_0200f5d0(self + 0xb0u, obj + 0xb0u, radius, dist_va) == 0) {
            continue;
        }
        out[count].obj = obj;
        out[count].dist = DS_FIELD_R(s32, dist_va, 0u);
        count++;
        if (count >= max) {
            break;
        }
    }
    if (count > 1u) {
        func_020dde64(out_va, count, 8u, DS_ADDR(func_0202cecc), work_va);
    }
    ds_stack_restore(sp_mark);
    return count;
}
