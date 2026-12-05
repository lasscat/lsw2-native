/* Converted from lsw2-cpp (func_020bca64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_020bca64 - spawns one particle for an emitter.
 *
 * 1. If the emitter's node list is full (0x40) its first node is recycled; else if the
 *    particle list is full the first particle's owner recycles one of its own nodes. Then
 *    nodes are recycled until the emitter is below its own limit.
 * 2. Takes a particle from the global free chain and a node from the emitter's free chain,
 *    links both in before their list tails and adds one reference to the emitter's RefObj.
 * 3. Initialises the particle: position (the emitter's, or the global Vec3 when either flag
 *    bit is set, plus the rotated Spec offset), the vector at +0x54, angles and scale, then
 *    calls the leading non-null entries of the six Cb pointers.
 * 4. Steps the Spec's three counters in up to three passes; a counter takes part in the pass
 *    given by its id, and the next pass only runs when a counter reached its limit.
 */
enum {
    FX_ONE      = 0x1000,
    POOL_SIZE   = 0x40,
    CB_COUNT    = 6,
    SLOT_COUNT  = 3,
    PASS_COUNT  = 3,
    EMITTER_F10 = 0x10,
    EMITTER_F29 = 0x20000000
};

/* Slot::flags */
enum {
    SLOT_BOUNCE  = 0x1,
    SLOT_HALF    = 0x2,
    SLOT_MIRROR  = 0x8,
    SLOT_REVERSE = 0x10,
    SLOT_ODD     = 0x20
};

static inline s32 FxMul(s32 x, s32 y) {
    return (s32) (((s64) x * y + 0x800) >> 12);
}

typedef struct Vec3 {
    s32 x, y, z;
} Vec3;

typedef struct Ang3 {
    u16 x, y, z;
} Ang3;

typedef struct RefObj {
    ds_ptr vtable;
    u8 pad04[8];
    s32 refs;
    s32 weak;
    u8 hold;
} RefObj;

typedef struct Slot {
    s32 pad0;
    u8 max;
    u8 cur;
    u8 id;
    u8 flags;
} Slot;

typedef struct Spec {
    ds_ptr vtable;
    u8 pad04[4];
    s32 f08;
    s32 f0c;
    u8 pad10[4];
    s32 speedA;
    s32 speedB;
    u8 pad1c[0x34 - 0x1c];
    s32 f34;
    s32 f38;
    s32 scaleA;
    s32 scaleB;
    u8 useDir;
    u8 pad45[3];
    Slot slots[SLOT_COUNT];
} Spec;

typedef struct Particle {
    u8 pad00[0x24];
    Vec3 pos;
    Vec3 scale;
    Ang3 ang;
    u8 pad42[2];
    u8 angDirty;
    u8 dirty;
    u8 pad46[2];
    ds_ptr owner;
    u8 pad4c[4];
    ds_ptr obj;
    Vec3 vel;
    u8 pad60[0xc];
    s32 f6c;
    s32 f70;
    s32 f74;
    s32 f78;
    u8 pad7c[0x8c - 0x7c];
    s16 f8c;
    u8 f8e;
    u8 f8f;
    ds_ptr next;
    ds_ptr prev;
} Particle;

typedef struct Node {
    ds_ptr p;
    ds_ptr next;
    ds_ptr prev;
} Node;

typedef struct Emitter {
    u8 pad00[0x24];
    Vec3 pos;
    u8 pad30[0x3c - 0x30];
    Ang3 ang;
    u8 pad42[0x48 - 0x42];
    ds_ptr spec;
    ds_ptr cbs[CB_COUNT];
    ds_ptr obj;
    u8 pad68[0x374 - 0x68];
    s32 count;
    ds_ptr head;
    ds_ptr tail;
    ds_ptr free;
    u32 flags;
    u8 pad388[4];
    s32 max;
    u16 f390;
    u8 pad392[2];
    u8 f394;
    u8 f395;
    u8 pad396;
    u8 f397;
} Emitter;

typedef struct Pool {
    u8 pad[0x35a0];
    s32 count;
    ds_ptr head;
    ds_ptr tail;
    ds_ptr free;
} Pool;

static inline void obj_release(ds_ptr o) {
    RefObj *obj = DS_PTR(RefObj, o);

    obj->refs -= 1;
    if (obj->refs == 0 && obj->hold == 0) {
        DS_VCALL(o, 0x08u, void (*)(ds_ptr), o);
    }
    if (obj->refs == 0 && obj->weak == 0) {
        func_020c099c(o);
    }
}

static inline void obj_acquire(ds_ptr o) {
    RefObj *obj = DS_PTR(RefObj, o);

    if (obj->refs == 0 && obj->hold == 0) {
        DS_VCALL(o, 0x04u, void (*)(ds_ptr), o);
    }
    obj->refs += 1;
}

static inline void node_unlink(ds_ptr e_va, ds_ptr n_va) {
    Emitter *e = DS_PTR(Emitter, e_va);
    Node *n = DS_PTR(Node, n_va);

    if (n->prev != 0) {
        DS_PTR(Node, n->prev)->next = n->next;
    }
    if (n->next != 0) {
        DS_PTR(Node, n->next)->prev = n->prev;
    }
    if (n_va == e->head) {
        e->head = n->next;
    }
    n->next = e->free;
    e->free = n_va;
    e->count -= 1;
}

/* Frees the emitter's first node: clears its particle's owner, drops one RefObj reference
 * and returns the particle and the node to their free chains. */
static inline void recycle(ds_ptr e_va) {
    Emitter *e = DS_PTR(Emitter, e_va);
    Pool *pool = DS_PTR(Pool, DS_ADDR(data_0210e1ec));
    ds_ptr n_va = e->count != 0 ? e->head : e->tail;
    Node *n = DS_PTR(Node, n_va);
    ds_ptr p_va = n->p;
    Particle *p = DS_PTR(Particle, p_va);

    p->owner = 0;
    obj_release(p->obj);

    /* inlined pool_remove: unlink p from the global particle pool */
    if (p->prev != 0) {
        DS_PTR(Particle, p->prev)->next = p->next;
    }
    if (p->next != 0) {
        DS_PTR(Particle, p->next)->prev = p->prev;
    }
    if (p_va == pool->head) {
        pool->head = p->next;
    }
    p->next = pool->free;
    pool->free = p_va;
    pool->count -= 1;

    node_unlink(e_va, n_va);
}

static inline s32 slot_step(Slot *s, s32 pass) {
    s32 step, limit, done;

    if (s->max == 0 || s->id != pass) {
        return 0;
    }
    done = 0;
    if (s->flags & SLOT_REVERSE) {
        step = -1;
        limit = 0xff;
    } else {
        step = 1;
        limit = s->max;
    }
    if (s->flags & SLOT_MIRROR) {
        s->cur = (u8) (s->max - 1 - s->cur);
        if (s->flags & SLOT_ODD) {
            s->cur = (u8) (s->cur + step);
            done = s->cur == limit;
        }
        s->flags ^= SLOT_ODD;
    } else {
        s->cur = (u8) (s->cur + step);
        done = s->cur == limit;
    }
    if (done) {
        if (s->flags & SLOT_BOUNCE) {
            s->cur = (u8) (s->cur + step * -2);
            s->flags ^= SLOT_REVERSE;
        } else if (s->flags & SLOT_HALF) {
            s->cur = (u8) (s->max >> 1);
        } else if (s->flags & SLOT_REVERSE) {
            s->cur = (u8) (s->max - 1);
        } else {
            s->cur = 0;
        }
        return 1;
    }
    return 0;
}

static inline void set_pos(Particle *p, Vec3 val) {
    if (p->pos.x != val.x || p->pos.y != val.y || p->pos.z != val.z) {
        p->pos = val;
        p->dirty = 1;
    }
}

static inline void set_scale(Particle *p, Vec3 val) {
    if (p->scale.x != val.x || p->scale.y != val.y || p->scale.z != val.z) {
        p->scale = val;
        p->dirty = 1;
    }
}

static inline void set_ang(Particle *p, Ang3 val) {
    if (!(val.x == p->ang.x && val.y == p->ang.y && val.z == p->ang.z)) {
        p->ang.x = val.x;
        p->ang.y = val.y;
        p->ang.z = val.z;
        p->angDirty = 1;
    }
}

static inline Vec3 vec_scale_val(const Vec3 *v, s32 s) {
    Vec3 r;
    r.z = FxMul(v->z, s);
    r.y = FxMul(v->y, s);
    r.x = FxMul(v->x, s);
    return r;
}

void func_020bca64(ds_ptr e) {
    Emitter *ep = DS_PTR(Emitter, e);
    Pool *pool = DS_PTR(Pool, DS_ADDR(data_0210e1ec));
    ds_ptr np_va, pat_va, nn_va, at_va;
    Particle *np, *pat;
    Node *nn, *at;
    Vec3 pos;
    ds_ptr mark, v0_va, v1_va, v2_va, vel_va;
    Vec3 sum, scale;
    Vec3 *v2p;
    const Vec3 *zero;
    s32 s, pass, j;
    bool any;

    if (ep->count == POOL_SIZE) {
        recycle(e);
    } else if (pool->count == POOL_SIZE) {
        ds_ptr first_va = pool->count != 0 ? pool->head : pool->tail;
        recycle(DS_PTR(Particle, first_va)->owner);
    }
    while (ep->count >= ep->max) {
        recycle(e);
    }

    np_va = pool->free;
    np = DS_PTR(Particle, np_va);
    pat_va = pool->tail;
    pat = DS_PTR(Particle, pat_va);
    pool->free = np->next;
    if (pat->prev != 0) {
        DS_PTR(Particle, pat->prev)->next = np_va;
    }
    np->prev = pat->prev;
    np->next = pat_va;
    pat->prev = np_va;
    if ((pat_va == pool->head) || (pool->count == 0)) {
        np->prev = pool->tail;
        pool->head = np_va;
    }
    pool->count += 1;

    nn_va = ep->free;
    nn = DS_PTR(Node, nn_va);
    at_va = ep->tail;
    at = DS_PTR(Node, at_va);
    ep->free = nn->next;
    if (at->prev != 0) {
        DS_PTR(Node, at->prev)->next = nn_va;
    }
    nn->prev = at->prev;
    nn->next = at_va;
    at->prev = nn_va;
    if ((at_va == ep->head) || (ep->count == 0)) {
        nn->prev = ep->tail;
        ep->head = nn_va;
    }
    ep->count += 1;
    nn->p = np_va;

    np->owner = e;
    np->obj = ep->obj;
    np->f70 = 0;
    np->f78 = 0;
    np->f6c = FX_ONE;
    obj_acquire(ep->obj);

    if (ep->f395 != 0) {
        if (ep->f397 == 0) {
            np->f8c = 0;
        } else {
            np->f8c = (s16) func_02062ab4(0, (s32) ep->f390 - 1);
        }
        np->f8e = ep->f394;
        np->f8f = 1;
    }

    mark = ds_stack_mark();
    v0_va = ds_stack_alloc((u32) sizeof(Vec3));
    v1_va = ds_stack_alloc(64u); /* 4x4 matrix */
    v2_va = ds_stack_alloc((u32) sizeof(Vec3));
    vel_va = ds_stack_alloc((u32) sizeof(Vec3));

    DS_PTR(Vec3, v2_va)->x = 0;
    DS_PTR(Vec3, v2_va)->y = 0;
    DS_PTR(Vec3, v2_va)->z = 0;
    DS_VCALL(ep->spec, 0x04u, void (*)(ds_ptr, ds_ptr), v2_va, ep->spec);
    MTX_Identity44_(v1_va);
    if ((ep->flags & EMITTER_F29) || (ep->flags & EMITTER_F10)) {
        pos = DS_GLOBAL(Vec3, data_020ff9b4);
        func_01ffa9e8(v1_va, (ds_ptr) ((u32) e + 60u));
    } else {
        pos = ep->pos;
        func_01ffa9e8(v1_va, (ds_ptr) ((u32) e + 60u));
    }
    func_01ffabe4(v0_va, v1_va, v2_va);
    v2p = DS_PTR(Vec3, v2_va);
    *v2p = *DS_PTR(Vec3, v0_va);

    sum.x = pos.x + v2p->x;
    sum.y = pos.y + v2p->y;
    sum.z = pos.z + v2p->z;
    set_pos(np, sum);

    if (DS_PTR(Spec, ep->spec)->useDir != 0) {
        s = func_02062ab4(DS_PTR(Spec, ep->spec)->speedA,
                          DS_PTR(Spec, ep->spec)->speedB);
        zero = DS_PTR(const Vec3, DS_ADDR(data_020ff9b4));
        if (v2p->x != zero->x || v2p->y != zero->y || v2p->z != zero->z) {
            func_0200ad80(vel_va, v2_va);
            np->vel = vec_scale_val(DS_PTR(Vec3, vel_va), s);
        } else {
            Vec3 *up = DS_PTR(Vec3, v0_va);
            up->x = 0;
            up->y = FX_ONE;
            up->z = 0;
            func_01ffabe4(vel_va, v1_va, v0_va);
            np->vel = vec_scale_val(DS_PTR(Vec3, vel_va), s);
        }
    } else {
        func_020bd75c(vel_va, (ds_ptr) ((u32) ep->spec + 20u));
        func_01ffabe4(v0_va, v1_va, vel_va);
        np->vel = *DS_PTR(Vec3, v0_va);
    }

    set_ang(np, ep->ang);
    np->f74 = (s32) ((u32) func_02062ab4(DS_PTR(Spec, ep->spec)->f08,
                                         DS_PTR(Spec, ep->spec)->f0c) << 12);
    np->f6c = func_02062ab4(DS_PTR(Spec, ep->spec)->f34,
                            DS_PTR(Spec, ep->spec)->f38);
    s = func_02062ab4(DS_PTR(Spec, ep->spec)->scaleA,
                      DS_PTR(Spec, ep->spec)->scaleB);
    scale.x = s;
    scale.y = s;
    scale.z = s;
    set_scale(np, scale);

    for (j = 0; j < CB_COUNT; j++) {
        ds_ptr cb = ep->cbs[j];
        if (cb == 0) {
            break;
        }
        DS_VCALL(cb, 0x00u, void (*)(ds_ptr, ds_ptr), cb, np_va);
    }

    for (pass = 0; pass < PASS_COUNT; pass++) {
        any = false;
        for (j = 0; j < SLOT_COUNT; j++) {
            any = (bool) (any | (slot_step(&DS_PTR(Spec, ep->spec)->slots[j], pass) != 0));
        }
        if (!any) {
            ds_stack_restore(mark);
            return;
        }
    }
    ds_stack_restore(mark);
}
