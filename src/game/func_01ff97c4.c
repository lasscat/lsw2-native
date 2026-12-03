/* Converted from lsw2-cpp (func_01ff97c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct StackEntry {
    u16 node;
    u16 far;
    s16 t[2];} StackEntry;

typedef struct Node {
    union {
        s32 d;
        u32 flags;
        struct {
            u32 leaf0 : 1;
            u32 leaf1 : 1;
            u32 solid : 1;
            u32 : 29;
        } f;
    } a;
    union {
        s32 w;
        struct {
            s16 x;
            s16 y;
        } n;
        struct {
            u32 axis : 2;
            u32 positive : 1;
            u32 : 29;
        } f;
    } b;
    s16 nz;
    u16 right;
} Node;

typedef struct Tree {
    u8 pad[0x10];
    s32 nodeOffset;} Tree;

typedef struct World {
    ds_ptr unk0;
    ds_ptr tree;
    Vec3 origin;} World;

typedef struct Hit {
    ds_ptr node;
    s32 t;} Hit;

typedef struct Mode {
    s32 value;} Mode;

static inline s32 FX_MUL(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline s32 dot_dir(const Vec3 *v, const Node *n) {
    s64 acc;
    acc = (s64) v->x * n->b.n.x;
    acc += (s64) v->y * n->b.n.y;
    acc += (s64) v->z * n->nz;
    return (s32) ((acc + 0x800) >> 12);
}

static inline s32 dot_rel(const Node *n, const Vec3 *v) {
    s64 acc;
    acc = (s64) n->b.n.x * v->x;
    acc += (s64) n->b.n.y * v->y;
    acc += (s64) n->nz * v->z;
    return (s32) ((acc + 0x800) >> 12);
}

static inline s32 dot3(const Vec3 *v, s32 x, s32 y, s32 z) {
    return (s32) (((s64) v->x * x + (s64) v->y * y + (s64) v->z * z + 0x800) >> 12);
}

static inline s32 dotn(const Vec3 *v, const Node *n) {
    return (s32) (((s64) v->x * n->b.n.x + (s64) v->y * n->b.n.y + (s64) v->z * n->nz + 0x800) >> 12);
}

static inline s32 dotc(const Vec3 *v, const Node *n) {
    return (s32) (((s64) v->x * (s32) n->b.n.x + (s64) v->y * (s32) n->b.n.y + (s64) v->z * (s32) n->nz + 0x800) >> 12);
}

static inline s32 dot6(s32 ax, s32 ay, s32 az, s32 bx, s32 by, s32 bz) {
    return (s32) (((s64) ax * bx + (s64) ay * by + (s64) az * bz + 0x800) >> 12);
}

static inline void vec_sub(Vec3 *out, const Vec3 *a, const Vec3 *b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void entry_copy(StackEntry *dst, const StackEntry *src) {
    u16 node = src->node;
    u16 far  = src->far;
    s16 t0   = src->t[0];
    s16 t1   = src->t[1];
    dst->node = node;
    dst->far  = far;
    dst->t[0] = t0;
    dst->t[1] = t1;
}

static inline void vec_sub_t(Vec3 *out, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline const s16 *fx16_zero(s16 *r) {
    *r = 0;
    return r;
}

static inline const s16 *fx16_clamp(s16 *r, s32 x) {
    if ((s16) x > 0x1000) {
        *r = 0x1000;
        return r;
    }
    *r = x;
    return r;
}

static inline s32 dotv(const Vec3 *a, const s16 *n) {
    return (s32) (((s64) a->x * n[0] + (s64) a->y * n[1] + (s64) a->z * n[2] + 0x800) >> 12);
}

static inline s32 vec_eq(const Vec3 *a, const Vec3 *b) {
    return a->x == b->x && a->y == b->y && a->z == b->z;
}

void func_01ff97c4(ds_ptr out_va, ds_ptr world_va, ds_ptr from_va, ds_ptr dir_va, s32 mode) {
    Hit *out = (out_va != 0u) ? DS_PTR(Hit, out_va) : NULL;
    World *world = (world_va != 0u) ? DS_PTR(World, world_va) : NULL;
    Vec3 *from = (from_va != 0u) ? DS_PTR(Vec3, from_va) : NULL;
    Vec3 *dir = (dir_va != 0u) ? DS_PTR(Vec3, dir_va) : NULL;
    StackEntry stack[40];
    Vec3 rel;
    Vec3 zero;
    StackEntry cur;
    s16 ts;
    s16 tmp;
    s16 lim;
    StackEntry *sp;
    Node *nodes;
    Node *node;
    s32 dn;
    s32 dist;
    s32 side;
    s32 front;
    s32 eps;
    s32 c0;
    s32 c1;
    s32 farc;
    s32 nearc;

    out->node = NULL;
    out->t    = 0x2000;
    zero.x    = 0;
    zero.y    = 0;
    zero.z    = 0;
    if (dir->x == zero.x && dir->y == zero.y && dir->z == zero.z) {
        return;
    }

    nodes = (Node *) ((u8 *) world->tree + world->tree->nodeOffset);
    rel.z = from->z - world->origin.z;
    rel.y = from->y - world->origin.y;
    rel.x = from->x - world->origin.x;

    sp = stack;
    do {
        s16 *t = sp->t;
        do {
            *t++ = 0;
        } while (t < (s16 *) (sp + 1));
        sp++;
    } while (sp < &stack[40]);

    stack[0].node = 0;
    stack[0].far  = 0xffff;
    stack[0].t[0] = 0;
    stack[0].t[1] = 0x1000;
    sp = stack;

    do {
        StackEntry *e = sp--;
        cur.node = e->node;
        cur.far  = e->far;
        cur.t[0] = e->t[0];
        cur.t[1] = e->t[1];
        if (out->t <= cur.t[0]) {
            return;
        }
        node = &nodes[cur.node];
        if (node->a.f.solid) {
            if (mode.value == 1) {
                continue;
            }
            if (cur.far != 0xffff) {
                out->node = &nodes[cur.far];
                out->t    = cur.t[0];
                return;
            }
        }
        dist = node->a.d;
        if (node->b.w >= 0x40000000) {
            s32 axis = node->b.f.axis;
            if (node->b.f.positive) {
                dn = (&dir->x)[axis];
                dist += (&rel.x)[axis];
            } else {
                dn = -(&dir->x)[axis];
                dist -= (&rel.x)[axis];
            }
        } else {
            s64 acc;
            acc = (s64) dir->x * node->b.n.x;
            acc += (s64) dir->y * node->b.n.y;
            acc += (s64) dir->z * node->nz;
            dn = (s32) ((acc + 0x800) >> 12);
            dist += dot_rel(node, &rel);
        }
        side  = dn >= 0;
        eps   = DS_GLOBAL(s32, data_027e022c);
        front = FX_MUL(dn, cur.t[side]) + dist >= -eps;
        if (FX_MUL(dn, cur.t[!side]) + dist > eps || !front) {
            if (!(node->a.d & (1 << front))) {
                (++sp)->node = front ? (node->a.f.leaf0 ? cur.node + 1 : node->right) : cur.node + 1;
            } else if (mode.value == front) {
                if (cur.far == 0xffff) {
                    return;
                }
                out->node = &nodes[cur.far];
                out->t    = cur.t[0];
                return;
            }
        } else {
            ts = *(dn == 0 ? fx16_zero(&tmp) : fx16_clamp(&lim, FX_Div(-dist, dn)));
            c0 = node->a.f.leaf0 ? -1 : cur.node + 1;
            c1 = node->a.f.leaf1 ? -1 : (node->a.f.leaf0 ? cur.node + 1 : node->right);
            nearc = side ? c0 : c1;
            farc  = side ? c1 : c0;
            if (farc >= 0) {
                (++sp)->node = farc;
                sp->far      = cur.node;
                if (dn != 0) {
                    sp->t[0] = ts;
                }
            } else if (side == mode.value) {
                out->node = node;
                out->t    = ts;
            }
            if (nearc >= 0) {
                (++sp)->node = nearc;
                sp->far      = cur.far;
                sp->t[0]     = cur.t[0];
                sp->t[1]     = *(dn != 0 ? &ts : &cur.t[1]);
            }
        }
    } while (sp >= stack);
}
