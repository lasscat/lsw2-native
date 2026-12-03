/* Converted from lsw2-cpp (func_0202d2bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020dde64(void *base, u32 n, u32 size, s32 (*cmp)(void *, void *), void *stack);

typedef struct {
    ds_ptr obj;
    s32 dist;} Entry;

typedef struct ListNode {
    ds_ptr obj;
    ds_ptr next;} ListNode;

typedef struct {
    u32 pad;
    ds_ptr head;} List;

typedef s32 (*VFunc)(void *);
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

static inline s32 obj_kind(void *o, s32 flag) {
    s32 k = ((ds_ptr) o)->kind();
    if ((u32) (k - 8) <= 1U) {
        if (flag != 0) {
            k = 2;
        }
    }
    return k;
}

u32 func_0202d2bc(ds_ptr arg0, ds_ptr self, ds_ptr out_va, u32 max) {
    Entry *out = (out_va != 0u) ? DS_PTR(Entry, out_va) : NULL;
    void *stack[8];
    struct {
        s32 tmp;
        s32 dist;
        s32 radius;
    } L;
    u32 count;
    ListNode *node;
    void *obj;
    s32 flag;
    s32 *rp;
    s32 kind;
    void *st;
    void *info;

    DS_FIELD_W(u8, arg0, 3, 3);
    info                     = DS_FIELD_R(ds_ptr, self, 0x5fc);
    L.radius                 = 0x64000;
    if (info != NULL) {
        func_0202cc14(&L.tmp, info);
        L.radius = L.tmp;
    }
    st   = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68);
    flag = L.dist = 0;
    rp            = &L.radius;
    if (DS_FIELD_R(u8, st, 0x47a) == 0x10) {
        flag = 1;
    }
    kind  = obj_kind(self, flag);
    count = 0;
    for (node = DS_FIELD_R(ds_ptr, DS_ADDR(data_027e0308), 4); node != NULL; node = node->next) {
        obj = node->obj;
        if (self == obj) {
            continue;
        }
        if ((DS_FIELD_R(u32, obj, 8) & 0x100803) != 0x100001) {
            continue;
        }
        if (func_0202d7f8(self, kind, obj, obj_kind(obj, flag)) == 0) {
            continue;
        }
        if (func_0200f5d0(self + 0xb0, (u8 *) obj + 0xb0, *rp, &L.dist) == 0) {
            continue;
        }
        out[count].obj  = obj;
        out[count].dist = L.dist;
        count++;
        if (count >= max) {
            break;
        }
    }
    if (count > 1) {
        func_020dde64(out, count, 8, func_0202cecc, stack);
    }
    return count;
}
