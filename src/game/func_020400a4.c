/* Converted from lsw2-cpp (func_020400a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

/* self object: vtable @+0, owner @+4, byte flags @+0xc/+0xd, inner @+0x10. */
typedef struct Holder {
    u32 vptr;
    ds_ptr owner;
    u8 pad8[4];
    u8 flag_c;
    u8 flag_d;
    u8 padE[2];
    ds_ptr inner;
} Holder;

/* owner object: vtable @+0, flags word @+8, ctrl @+0x690. */
typedef struct Owner {
    ds_ptr vtable;
    u8 pad4[4];
    u32 flags;
    u8 pad0c[0x690 - 0xc];
    ds_ptr ctrl;
} Owner;

/* allocated inner object, size 0x9c. */
typedef struct Inner {
    s32 state;
    u8 pad4[4];
    ds_ptr parent;
    ds_ptr owner;
    u8 pad10[4];
    s32 f14, f18, f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40;
    u8 pad44[4];
    s32 f48;
    u8 pad4c[4];
    s32 arr50[2];
    s32 f58, f5c, f60;
    u8 pad64[8];
    s32 f6c, f70, f74;
    Vec3 center;
    Vec3 pts[2];
} Inner;

typedef struct Src {
    u8 pad0[0x34];
    ds_ptr list;
} Src;

typedef struct Mid {
    u8 pad0[4];
    ds_ptr p;
} Mid;

typedef struct Root {
    u8 pad[0x38c];
    ds_ptr mid;
} Root;

typedef struct Glob {
    u8 pad[0x68];
    ds_ptr root;
} Glob;

enum {
    INNER_SIZE = 0x9c
};
enum {
    OWNER_FLAG_BIT25 = 0x2000000
};

static inline void vec_init(Vec3 *o, s32 x, s32 y, s32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

/* owner vtable slot byte offset 0x24: this, s32, s32, s32, s32. */
typedef void (*owner_action_fn)(ds_ptr, s32, s32, s32, s32);

ds_ptr func_020400a4(ds_ptr self_va, ds_ptr owner_va, s32 arg2) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr tmp_va = ds_stack_alloc(0xCu);
    ds_ptr v_va = ds_stack_alloc(0xCu);
    Holder *self = DS_PTR(Holder, self_va);
    ds_ptr obj_va;
    u32 i;

    /* Inlined base/derived ctor chain: two vtable stores then byte flags. */
    self->vptr = DS_ADDR(data_020fdbc4);
    self->owner = owner_va;
    self->flag_c = 0;
    self->flag_d = 0;
    self->vptr = DS_ADDR(data_020fe1ec);

    obj_va = func_0205e824(INNER_SIZE);
    if (obj_va != 0u) {
        Inner *obj = DS_PTR(Inner, obj_va);
        ds_ptr inner_owner_va;
        ds_ptr src_va, list_va;

        obj->parent = self_va;
        obj->f14 = 0;
        obj->f18 = 0;
        obj->f1c = 0;
        obj->f20 = 0;
        obj->f24 = 0;
        obj->f28 = 0;
        obj->f2c = 0;
        obj->f30 = 0;
        obj->f34 = 0;
        obj->f38 = 0;
        obj->f3c = 0;
        obj->f40 = 0;
        func_02027ff0(obj_va + 0x48u);
        func_020e46bc(obj_va + 0x50u, 2u, 4u,
                      DS_ADDR(func_020402d0), DS_ADDR(func_02040078));
        obj->f58 = 0;
        obj->f5c = 0;
        obj->f60 = 0;
        obj->f6c = 0;
        obj->f70 = 0;
        obj->f74 = arg2;
        obj->center.x = 0;
        obj->center.y = 0;
        obj->center.z = 0;
        {
            Vec3 *p = obj->pts;
            do {
                p->x = 0;
                p->y = 0;
                p->z = 0;
                p++;
            } while (p < obj->pts + 2);
        }

        inner_owner_va = obj->owner = DS_PTR(Holder, obj->parent)->owner;
        DS_PTR(Owner, inner_owner_va)->flags |= OWNER_FLAG_BIT25;
        func_0202934c(tmp_va, inner_owner_va);
        vec_set(&obj->center, DS_PTR(Vec3, tmp_va));

        src_va = DS_PTR(Mid, DS_PTR(Root, DS_PTR(Glob, DS_ADDR(data_0210930c))->root)->mid)->p;
        if (DS_FIELD_R(u16, src_va, 0x44u) >= 1u) {
            list_va = DS_FIELD_R(ds_ptr, src_va, 0x34u);
            if (func_02067b18(list_va + 0x50u) >= 2u) {
                Vec3 *pv = DS_PTR(Vec3, v_va);
                for (i = 0; i < 2; i++) {
                    Vec3s *s = DS_PTR(Vec3s, func_02067b0c(list_va + 0x50u, (s32)i));
                    vec_init(pv, (s32)((u32)(s32)s->x << 12u),
                                 (s32)((u32)(s32)s->y << 12u),
                                 (s32)((u32)(s32)s->z << 12u));
                    if (&obj->pts[i] != pv) {
                        Vec3 *d = &obj->pts[i];
                        d->x = pv->x;
                        d->y = pv->y;
                        d->z = pv->z;
                    }
                }
            }
        }
        obj->state = 0;
    }
    self->inner = obj_va;
    DS_PTR(Owner, self->owner)->ctrl = self_va;
    DS_VCALL(owner_va, 0x24u, owner_action_fn, owner_va, 0, 1, 1, 0);
    ds_stack_restore(mark);
    return self_va;
}
