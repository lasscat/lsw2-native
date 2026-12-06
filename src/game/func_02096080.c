/* Converted from lsw2-cpp (func_02096080) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    s16 x;
    s16 y;
    s16 z;} Vec3s;

typedef struct {
    u8 pad0[0x24];
    Vec3 pos;
    Vec3 scale;
    Vec3s rot;
    s16 padr;
    u8 f1;
    u8 f2;} Params;

typedef struct {
    u8 pad0[0xb0];
    Vec3 pos;
    u8 pad1[0xd1 - 0xbc];
    u8 fd1;} Spawned;

typedef struct {
    u8 pad0[0x600 + 0xf0];
    u16 f6f0;} Entry;

typedef struct {
    u8 pad0[0x3b];
    u8 f3b;} Owner;

typedef struct {
    u8 pad0[0x6];
    u8 f6;
    u8 pad1;
    s32 f8;
    u8 pad2[0x42 - 0xc];
    u8 f42;
    u8 pad3;
    Vec3 pos;} Mgr;

typedef struct {
    u8 pad0[0x41];
    s8 f41;} Slot;

typedef struct {
    u8 pad0[0xad0];
    ds_ptr fad0;} Big;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline int vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x == b->x && a->y == b->y && a->z == b->z) {
        return 0;
    }
    return 1;
}

void func_02096080(ds_ptr self_va, ds_ptr arg1) {
    Owner *self = (self_va != 0u) ? DS_PTR(Owner, self_va) : NULL;
    Vec3 v;
    ds_ptr mark;
    ds_ptr b_va;
    ds_ptr sp_va;
    Spawned *sp;
    ds_ptr m_va;
    Mgr *m;
    ds_ptr e;

    /* ldr r0,[data_02109358 + f3b << 2] : table of DS entity addresses. */
    e = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), (u32) self->f3b * 4u);
    if (arg1 != e) {
        return;
    }
    if ((DS_GLOBAL(u32, data_027e02a8) & 0x40u) == 0) {
        if (DS_FIELD_R(u16, e, 0x6f0) != 0xea) {
            return;
        }
        func_02006220(e, 0);
        sp_va = func_0205e80c(0x6f8, 0, 4);
        sp = (sp_va != 0u) ? DS_PTR(Spawned, sp_va) : NULL;
        if (sp != NULL) {
            Params *b;
            mark = ds_stack_mark();
            b_va = ds_stack_alloc((u32) sizeof(Params));
            b = DS_PTR(Params, b_va);
            b->pos.x   = 0;
            b->pos.y   = 0;
            b->pos.z   = 0;
            b->scale.x = 0x1000;
            b->scale.y = 0x1000;
            b->scale.z = 0x1000;
            b->rot.x   = 0;
            b->rot.y   = 0;
            b->rot.z   = 0;
            b->f1      = 1;
            b->f2      = 1;
            func_020029c4(sp_va, 2, 0x17u, 0, b_va);
            ds_stack_restore(mark);
        }
        /* Literal data_02107860 holds the manager pointer (ldr r4, .L; ldr ip,[r4]). */
        m_va = DS_GLOBAL(ds_ptr, data_02107860);
        m    = DS_PTR(Mgr, m_va);
        v.x = 0;
        v.y = 0;
        v.z = 0;
        vec_set(&v, &m->pos);
        if (vec_ne(&sp->pos, &v)) {
            vec_set(&sp->pos, &v);
            sp->fd1 = 1;
        }
        func_0209bce0((s32) m_va, (s32) self->f3b, 5);
        m_va   = DS_GLOBAL(ds_ptr, data_02107860);
        m      = DS_PTR(Mgr, m_va);
        m->f6  = 1;
        m->f8  = 0;
        m->f42 = 0;
        func_0209bd50((s32) m_va, -1);
    } else {
        s8 c = DS_FIELD_R(s8, DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad0), 0x41);
        if (c == -1) {
            return;
        }
        if (c != (s8) self->f3b) {
            return;
        }
        func_020b04f0(DS_ADDR(data_0210794c), 0x1d, 0, 0xff);
    }
}
