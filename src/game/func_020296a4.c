/* Converted from lsw2-cpp (func_020296a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Action request handler: if the target object (arg1) has the flagged part and
 * is not blocked, a bit in arg2 selects a request code (2->3, 0xc->4, 0x10->6,
 * 0x20->5) stored via func_0202969c; the first three also turn the object to
 * face the position at arg0+0x64 (angle from func_020985d8 of the x/z offset).
 * Returns 1 if a request was handled, else 0. Request meaning not proved.
 */
typedef struct {
    s32 x;
    s32 y;
    s32 z;} V3;

typedef struct {
    s32 v;} Fx;

typedef struct {
    Fx qx;
    Fx qz;} Q2;

typedef struct {
    Fx dx;
    Fx dy;
    Fx dz;} D3;

static inline void face_to(ds_ptr obj_va, V3 *b, Q2 *q, D3 *l, ds_ptr ang_va) {
    s32 v0;
    s32 v1;
    s32 v2;

    v2      = b->z - DS_FIELD_R(s32, obj_va, 0xb8);
    v1      = b->y - DS_FIELD_R(s32, obj_va, 0xb4);
    v0      = b->x - DS_FIELD_R(s32, obj_va, 0xb0);
    l->dz.v = v2;
    l->dy.v = v1;
    l->dx.v = v0;
    l->dx.v = v0; // FAKE: repeated stores keep the original store order
    l->dy.v = v1; // FAKE: repeated stores keep the original store order
    l->dz.v = v2; // FAKE: repeated stores keep the original store order
    q->qz   = l->dz;
    q->qx   = l->dx;
    *DS_PTR(u16, ang_va) = func_020985d8(l->dx.v, l->dz.v);
    func_0204a5f8((ds_ptr)((u32)obj_va + (u32)0x5ce), ang_va);
}

s32 func_020296a4(ds_ptr arg0, ds_ptr arg1, u32 arg2) {
    struct {
        Q2 q[3];
        D3 d[3];
    } loc;
    ds_ptr p = DS_FIELD_R(ds_ptr, arg1, 0x5f8);

    if (p == 0u || !(DS_FIELD_R(u8, p, 0xc) & 2) || DS_FIELD_R(u8, arg1, 0x5d6) != 0 ||
        (DS_GLOBAL(u32, data_02104d90) & 1)) {
        return 0;
    }
    if (arg2 & 2) {
        ds_ptr ang_mark = ds_stack_mark();
        ds_ptr a1_va = ds_stack_alloc((u32)2);
        func_0202969c(arg0, 3);
        func_02004b78((s32) arg1, 0xb);
        face_to(arg1, DS_PTR(V3, (u32)arg0 + (u32)0x64), &loc.q[2], &loc.d[2], a1_va);
        ds_stack_restore(ang_mark);
    } else if (arg2 & 0xc) {
        ds_ptr ang_mark = ds_stack_mark();
        ds_ptr a2_va = ds_stack_alloc((u32)2);
        func_0202969c(arg0, 4);
        func_02004b78((s32) arg1, 0xb);
        face_to(arg1, DS_PTR(V3, (u32)arg0 + (u32)0x64), &loc.q[1], &loc.d[1], a2_va);
        ds_stack_restore(ang_mark);
    } else if (arg2 & 0x10) {
        ds_ptr ang_mark = ds_stack_mark();
        ds_ptr a3_va = ds_stack_alloc((u32)2);
        func_0202969c(arg0, 6);
        func_02004b78((s32) arg1, 0x2e);
        face_to(arg1, DS_PTR(V3, (u32)arg0 + (u32)0x64), &loc.q[0], &loc.d[0], a3_va);
        ds_stack_restore(ang_mark);
    } else if (arg2 & 0x20) {
        if (DS_FIELD_R(s32, arg1, 0x6ac) != 0) {
            func_0202969c(arg0, 5);
            func_02007268(arg1);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
