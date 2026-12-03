/* Converted from lsw2-cpp (func_020bc568) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    CB_COUNT = 6,
    FX_HALF  = 0x800,
    FX_ONE   = 0x1000
};

/* One-word by-value fixed-point time step (20.12 format). */
typedef struct {
    s32 v;} Step;

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct RefObj {
    ds_ptr vtable;
    u8 pad04[8];
    s32 refs;
    s32 weak;
    u8 hold;} RefObj;

typedef struct Emitter Emitter;

typedef struct Particle {
    u8 pad00[0x24];
    Vec3 pos;
    u8 pad30[0x15];
    u8 dirty;
    u8 pad46[2];
    ds_ptr owner;
    u8 pad4c[4];
    ds_ptr obj;
    Vec3 vel;
    u8 pad60[0x10];
    s32 f70; /* elapsed lifetime (20.12) */
    s32 f74; /* max lifetime (20.12) */
    s32 f78; /* normalized progress f70 / f74 (20.12) */
    u8 pad7c[0x10];
    u16 f8c;
    u8 f8e;
    u8 f8f;
    ds_ptr next;
    ds_ptr prev;} Particle;

typedef struct Node {
    ds_ptr p;
    ds_ptr next;
    ds_ptr prev;} Node;

typedef struct Emitter {
    u8 pad00[0x4c];
    ds_ptr cbs[CB_COUNT];
    u8 pad64[4];
    u8 owner[0x374 - 0x68];
    s32 count;
    ds_ptr head;
    ds_ptr tail;
    ds_ptr free;
    u8 pad384[0xc];
    u16 f390;
    u8 pad392[2];
    u8 f394;
    u8 f395;
    u8 f396;} Emitter;

typedef struct {
    u8 pad[0x5a0];
    s32 count;
    ds_ptr head;
    ds_ptr tail;
    ds_ptr free;} Pool;

/* Rounded 20.12 fixed-point multiply. */
static inline s32 fx_mul(s32 a, s32 b) {
    s64 t = (s64) a * b;
    t     = (t + FX_HALF) >> 12;
    return (s32) t;
}

static inline s32 vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline void vec_copy(Vec3 *dst, const Vec3 *src) {
    if (dst != src) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
}

static inline void set_pos(Particle *p, const Vec3 *val) {
    if (vec_ne(&p->pos, val)) {
        vec_copy(&p->pos, val);
        p->dirty = 1;
    }
}

/* Drops one reference on o; invokes RefObj::release() (slot 2) when refs hits 0
 * with hold clear, and frees via func_020c099c when refs and weak are both 0. */
static inline void obj_release(ds_ptr o) {
    o->refs -= 1;
    if (o->refs == 0 && o->hold == 0) {
        DS_VCALL(o, 0x08u, void (*)(ds_ptr), o);
    }
    if (o->refs == 0 && o->weak == 0) {
        func_020c099c((void **) o);
    }
}

static inline void node_unlink(Emitter *e, Node *n) {
    if (n->prev != 0) {
        n->prev->next = n->next;
    }
    if (n->next != 0) {
        n->next->prev = n->prev;
    }
    if (n == e->head) {
        e->head = n->next;
    }
    n->next = e->free;
    e->free = n;
    e->count -= 1;
}

static inline void pool_remove_1(Particle *p) {
    Particle **ph;
    Particle **pf;
    s32 *pc;
    if (p->prev != 0) {
        p->prev->next = p->next;
    }
    if (p->next != 0) {
        p->next->prev = p->prev;
    }
    ph = DS_ADDR(data_02111790);
    if (p == *ph) {
        *ph = p->next;
    }
    pf      = DS_ADDR(data_02111798);
    p->next = *pf;
    *pf     = p;
    pc      = DS_ADDR(data_0211178c);
    (*pc)--;
}

/* Advances all active particles on an emitter by one 20.12 fixed-point step (dt).
 * 1. Runs up to CB_COUNT leading non-null filter callbacks (func_020bdfcc) on the
 *    emitter's list at +0x68.
 * 2. Walks the emitter's node list: accumulates dt into each particle's lifetime
 *    (+0x70) and recycles expired particles (deferring removal of the head node until
 *    after the loop). Active particles start an async divide (+0x70 / +0x74), add
 *    velocity (unscaled + step counter update when dt == FX_ONE, else scaled by dt)
 *    to pos (+0x24), and store the rounded division result in +0x78.
 * 3. Recycles the deferred head node if it expired during the pass. */
void func_020bc568(ds_ptr self_va, s32 dt) {
    Emitter *self = (self_va != 0u) ? DS_PTR(Emitter, self_va) : NULL;
    s32 i;
    bool deferred;
    ds_ptr o;
    Node *n;
    s32 dt_v;
    Particle *p;
    Node *first;
    Node *m;
    Particle **ph;
    Particle **pf;

    for (i = 0; i < CB_COUNT; i++) {
        if (self->cbs[i] == 0) {
            break;
        }
        func_020bdfcc(self->cbs[i], self->owner, dt);
    }

    deferred = false;
    n        = self->count != 0 ? self->head : self->tail;
    dt_v     = dt.v;
    while (n != self->tail) {
        p = n->p;
        p->f70 += dt_v;
        if (p->f70 >= p->f74) {
            first = self->count != 0 ? self->head : self->tail;
            if (n == first) {
                deferred = true;
            } else {
                n           = n->prev;
                m           = n->next;
                m->p->owner = 0;
                o           = m->p->obj;
                o->refs -= 1;
                if (o->refs == 0 && o->hold == 0) {
                    DS_VCALL(o, 0x08u, void (*)(ds_ptr), o);
                }
                if (o->refs == 0 && o->weak == 0) {
                    func_020c099c((void **) o);
                }
                pool_remove_1(m->p);
                node_unlink(self, m);
            }
        } else {
            FX_DivAsync(p->f70, p->f74);
            if (dt_v == FX_ONE) {
                {
                    Vec3 tmp;
                    const Vec3 *pos = &p->pos;
                    const Vec3 *vel = &p->vel;
                    tmp.z           = pos->z + vel->z;
                    tmp.y           = pos->y + vel->y;
                    tmp.x           = pos->x + vel->x;
                    set_pos(p, &tmp);
                }
                if (self->f395 != 0) {
                    p->f8e--;
                    if (p->f8e == 0xff) {
                        p->f8c++;
                        if (p->f8c >= self->f390) {
                            p->f8c = self->f396 != 0 ? 0 : self->f390 - 1;
                        }
                        p->f8e = self->f394;
                        p->f8f = 1;
                    }
                }
            } else {
                {
                    Vec3 tmp;
                    const Vec3 *pos = &p->pos;
                    const Vec3 *vel = &p->vel;
                    s32 vz          = fx_mul(vel->z, dt_v);
                    s32 vy          = fx_mul(vel->y, dt_v);
                    s32 vx          = fx_mul(vel->x, dt_v);
                    tmp.z           = pos->z + vz;
                    tmp.y           = pos->y + vy;
                    tmp.x           = pos->x + vx;
                    set_pos(p, &tmp);
                }
            }
            p->f78 = func_020c930c();
        }
        n = n->next;
    }

    if (deferred) {
        m           = self->count != 0 ? self->head : self->tail;
        m->p->owner = 0;
        obj_release(m->p->obj);
        p  = m->p;
        pf = DS_ADDR(data_02111798);
        if (p->prev != 0) {
            p->prev->next = p->next;
        }
        if (p->next != 0) {
            p->next->prev = p->prev;
        }
        ph = DS_ADDR(data_02111790);
        if (p == *ph) {
            *ph = p->next;
        }
        p->next = *pf;
        *pf     = p;
        DS_GLOBAL(Pool, data_021111ec).count--;
        node_unlink(self, m);
    }
}
