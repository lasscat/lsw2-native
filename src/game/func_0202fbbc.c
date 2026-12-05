/* Converted from lsw2-cpp (func_0202fbbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity2FBBC to DS_VCALL */

// A three word position value with the assignment the original performs,
// lowered to pure C11 (same guard and the same `return d` as operator=).
typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec32FBBC;

#define ENT(obj) DS_FIELD_R(ds_ptr, obj, 4)

void func_0202fbbc(ds_ptr obj, s32 a1, s32 a2) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr v_va = ds_stack_alloc(12u);
    Vec32FBBC *v = DS_PTR(Vec32FBBC, v_va);
    ds_ptr ent = ENT(obj);
    ds_ptr p;
    s32 code;
    s32 res;

    if (a2 == -1) {
        code = (s32)DS_FIELD_R(u8, DS_ADDR(data_020ef582),
                               (u32)DS_FIELD_R(u8, ent, 0x6bb) * 24u);
    } else {
        code = a2;
    }
    if (DS_FIELD_R(u8, DS_ADDR(data_020ef582),
                   (u32)DS_FIELD_R(u8, ent, 0x6bb) * 24u) == 2u) {
        code = 2 + (DS_FIELD_R(u8, obj, 0x1e) & 1u ? 1 : 0);
    }

    DS_FIELD_R(u8, obj, 0x1e) ^= 1;

    p = DS_FIELD_R(ds_ptr, ent, 0x30);
    v->x = DS_FIELD_R(u32, ent, 0xb0);
    v->y = DS_FIELD_R(u32, ent, 0xb4);
    v->z = DS_FIELD_R(u32, ent, 0xb8);
    if (p != 0) {
        Vec32FBBC *src = DS_PTR(Vec32FBBC, p + 4u);

        if (v != src) {
            v->x = src->x;
            v->y = src->y;
            v->z = src->z;
        }
    }

    {
        ds_ptr e = ent;
        res = DS_VCALL(e, 0x44u, s32 (*)(ds_ptr), e);
        func_02010c6c(ent, code, 0, res, (s32)DS_FIELD_R(u8, e, 0x5da), v_va, a1, 0);
    }
    ds_stack_restore(mark);
}
