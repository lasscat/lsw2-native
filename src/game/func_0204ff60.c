/* Converted from lsw2-cpp (func_0204ff60) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_0204ff60: builds the Big result for self/obj (the self->f0 == 0 path of
 * func_0204fa60) and notifies the objects involved.
 *
 * Steps: fetch a placement from obj->f20 (+4, +0x14) via func_0204c5fc; clear a
 * 0x48-byte Hit block; when dir is non-zero, fill it from func_0204dbd8 (obj->f8
 * has both bits 0x80 and 0x100) or func_0204f1ec (only bit 0x100). The Hit block
 * is handed to func_0204e66c, which writes out. out goes to func_020502c8. If
 * the Hit has b or an object in c, obj's f10 callback gets a Msg (who = that
 * object; kind 0 when present, else 1 if out->c was set while self->f0 == 0,
 * else 2), and the object itself is called back with who = obj.
 */
typedef struct Obj Obj;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} V3;

typedef struct {
    V3 a;
    s32 b;
    s32 c;
    s32 d;
    V3 e;
    s32 f;
} Big;

typedef struct {
    s32 s;
    V3 v;
} Pair;

typedef struct {
    V3 a;
    s32 b;
    union {
        s32 c;
        ds_ptr obj;
    } u;
    s32 d;
    Pair p[3];
} Hit;

typedef struct {
    ds_ptr who;
    u8 kind;
} Msg;

typedef struct {
    u8 pad[0x26];
    u8 f26;
} Node;

typedef struct Obj {
    u8 pad0[0x8];
    u32 f8;
    u8 pad1[0x4];
    ds_ptr f10;
    u8 pad2[0xC];
    ds_ptr f20;
} Obj;

typedef struct {
    V3 pos;
    V3 rot;
} Place;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad;
    s32 f4;
} Self;

enum {
    OBJ_BIT_80  = 0x80,
    OBJ_BIT_100 = 0x100
};

typedef void (*F10Fn)(ds_ptr, ds_ptr);

static inline void vec_set(V3 *d, const V3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void hit_set(Hit *d, const Hit *s) {
    vec_set(&d->a, &s->a);
    d->b      = s->b;
    d->u.c    = s->u.c;
    d->d      = s->d;
    d->p[0].s = s->p[0].s;
    vec_set(&d->p[0].v, &s->p[0].v);
    d->p[1].s = s->p[1].s;
    vec_set(&d->p[1].v, &s->p[1].v);
    d->p[2].s = s->p[2].s;
    vec_set(&d->p[2].v, &s->p[2].v);
}

void func_0204ff60(ds_ptr out_va, ds_ptr self_va, ds_ptr obj_va, ds_ptr dir_va, ds_ptr arg3, s32 a, s32 b, s32 c) {
    Big *out = (out_va != 0u) ? DS_PTR(Big, out_va) : NULL;
    Self *self = (self_va != 0u) ? DS_PTR(Self, self_va) : NULL;
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    V3 *dir = (dir_va != 0u) ? DS_PTR(V3, dir_va) : NULL;
    ds_ptr mark;
    ds_ptr ds_pos;
    ds_ptr ds_hit;
    ds_ptr ds_t;
    ds_ptr ds_msg;
    ds_ptr node_va;
    ds_ptr who;
    Place *pos;
    Hit *hit;
    Hit *t;
    Msg *msg;
    s32 flag;
    Pair *p;

    mark   = ds_stack_mark();
    msg    = DS_PTR(Msg, ds_stack_alloc(sizeof(Msg)));
    pos    = DS_PTR(Place, ds_stack_alloc(sizeof(Place)));
    t      = DS_PTR(Hit, ds_stack_alloc(sizeof(Hit)));
    hit    = DS_PTR(Hit, ds_stack_alloc(sizeof(Hit)));
    ds_msg = ds_host_to_va(msg);
    ds_pos = ds_host_to_va(pos);
    ds_t   = ds_host_to_va(t);
    ds_hit = ds_host_to_va(hit);

    node_va = obj->f20;
    func_0204c5fc(ds_pos, (s32) ((u32) node_va + 4), (s32) ((u32) node_va + 0x14));
    hit->a.x = 0;
    hit->a.y = 0;
    hit->a.z = 0;
    hit->b   = 0;
    hit->u.c = 0;
    hit->d   = 0;
    p        = hit->p;
    do {
        p->s   = 0;
        p->v.x = 0;
        p->v.y = 0;
        p->v.z = 0;
        p++;
    } while (p < hit->p + 3);
    flag = 0;

    if (dir->x != 0 || dir->y != 0 || dir->z != 0) {
        if ((obj->f8 & OBJ_BIT_80) == OBJ_BIT_80 && (obj->f8 & OBJ_BIT_100) == OBJ_BIT_100) {
            func_0204dbd8(ds_t, obj_va, node_va, ds_pos, dir_va, arg3);
            hit_set(hit, t);
        } else if ((obj->f8 & OBJ_BIT_100) == OBJ_BIT_100) {
            func_0204f1ec(ds_t, obj_va, (s32) ds_pos, (s32) dir_va, (s32) arg3);
            hit_set(hit, t);
        }
    }

    func_0204e66c(out_va, obj_va, ds_pos, arg3, a, b, c, ds_hit);
    if (out->c != 0 && self->f0 == 0) {
        flag = 1;
    }
    func_020502c8(self_va, out_va);

    if (hit->b != 0 || hit->u.c != 0 || hit->u.obj != 0u) { // FAKE: re-tests the same word as a pointer; the original reloads it
        who       = hit->u.obj;
        msg->who  = who;
        msg->kind = 0;
        if (msg->who == 0u) {
            if (flag) {
                msg->kind = 1;
            } else {
                msg->kind = 2;
            }
        }
        DS_ICALL(DS_FIELD_R(ds_ptr, obj_va, 0x10), F10Fn, obj_va, ds_msg);
        if (hit->u.obj != 0u) {
            who      = hit->u.obj;
            msg->who = obj_va;
            DS_ICALL(DS_FIELD_R(ds_ptr, who, 0x10), F10Fn, who, ds_msg);
        }
    }
    ds_stack_restore(mark);
}
