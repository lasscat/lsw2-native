/* Converted from lsw2-cpp (func_02033b30) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct Obj {
    ds_ptr vtable;
    u8 pad4[4];
    u32 flags;
    u8 pad0c[0xa4];
    Vec3 pos;} Obj;

typedef struct {
    u8 pad0[4];
    ds_ptr obj;
    u8 pad8[5];
    u8 state;
    u8 pad0e[2];
    Vec3 pos;} Owner;

typedef struct {
    u8 pad0[0x4c];
    ds_ptr slots[1];} Mgr;

typedef struct {
    u8 pad0[8];
    u32 f8;
    u8 pad0c[0x38];
    Vec3 pos;
    u8 active;
    u8 pad51[3];} Sys;

typedef struct {
    s32 v;} Fx;

/* Slot 0x24 of the obj vtable: void (*)(ds_ptr, s32, s32, s32, s32). */
typedef void (*VCallFn)(ds_ptr, s32, s32, s32, s32);

// Stores the double as 20.12 fixed point (multiplies by 4096.0, truncates with _dfix).

static inline void sys_set(Sys *d, const Vec3 *s) {
    if (&d->pos != s) {
        d->pos.x = s->x;
        d->pos.y = s->y;
        d->pos.z = s->z;
    }
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

// FAKE: sysp_va is an unused second parameter (every slot-3 override in the sibling
// vtables takes only the object) reused as the holder of DS_ADDR(data_02107860); parameters
// are coloured after the loop counter, which gives i r7 and sysp r8.
void func_02033b30(ds_ptr self, ds_ptr sysp_va) {
    Owner *selfp = (self != 0u) ? DS_PTR(Owner, self) : NULL;
    ds_ptr mgr_va = DS_ADDR(data_0210930c);
    ds_ptr sys_va = DS_GLOBAL(ds_ptr, data_02107860);
    Sys *sysp = (sys_va != 0u) ? DS_PTR(Sys, sys_va) : NULL;
    ds_ptr first_va;
    ds_ptr obj_va = selfp->obj;
    ds_ptr mark;
    ds_ptr a_va;
    ds_ptr b_va;
    ds_ptr pos_va;
    s32 *a;
    s32 *b;
    Vec3 *pos;
    Fx rad;
    u8 i;

    mark = ds_stack_mark();
    a_va = ds_stack_alloc(sizeof(s32));
    a = DS_PTR(s32, a_va);
    b_va = ds_stack_alloc(sizeof(s32));
    b = DS_PTR(s32, b_va);
    pos_va = ds_stack_alloc(sizeof(Vec3));
    pos = DS_PTR(Vec3, pos_va);

    func_02007f24(a_va, 12.0);
    func_02007f24(b_va, 4.0);
    {
        s32 *pb = b;
        if (pb) { // FAKE: always-true local address test steers the sp+8 load through a register.
            rad.v = *pb + *a;
        } else {
            rad.v = *a;
        }
    }
    first_va = DS_FIELD_R(ds_ptr, mgr_va, 0x4c);
    *pos = DS_PTR(Obj, first_va)->pos;
    if (sysp->active != 0) {
        for (i = 0; i < DS_PTR(const u8, DS_ADDR(data_021027f8))[0x29]; i++) {
            ds_ptr slot_va = DS_FIELD_R(ds_ptr, mgr_va, 0x4c + ((u32) i << 2));
            vec_set(pos, &DS_PTR(Obj, slot_va)->pos);
            if (func_0200aef8(pos_va, obj_va + 0xb0u, rad.v) != 0) {
                func_020063d4(DS_PTR(const u32, DS_ADDR(data_02109358))[i], 0xea, 0);
                DS_FIELD_W(u32, obj_va, 8, DS_FIELD_R(u32, obj_va, 8) | 2u);
                sysp->f8 = 0;
                func_0209bd50((s32) sys_va, (s32) (s8) i);
                ds_stack_restore(mark);
                return;
            }
        }
    }
    switch (selfp->state) {
        case 0:
            DS_VCALL(obj_va, 0x24u, VCallFn, obj_va, 0, 1, 1, 0);
            vec_set(&selfp->pos, pos);
            selfp->state = 1;
            sys_set(sysp, DS_PTR(const Vec3, obj_va + 0xb0u));
            break;
        case 1:
        case 2:
            break;
    }
    ds_stack_restore(mark);
}
