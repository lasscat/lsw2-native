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

static inline s32 FX_MUL(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline s32 dot_rel(const Node *n, const Vec3 *v) {
    s64 acc;
    acc = (s64) n->b.n.x * v->x;
    acc += (s64) n->b.n.y * v->y;
    acc += (s64) n->nz * v->z;
    return (s32) ((acc + 0x800) >> 12);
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
    *r = (s16)x;
    return r;
}

void func_01ff97c4(ds_ptr out_va, ds_ptr world_va, ds_ptr from_va, ds_ptr dir_va, s32 mode) {
    Hit *out = DS_PTR(Hit, out_va);
    World *world = DS_PTR(World, world_va);
    Vec3 *from = DS_PTR(Vec3, from_va);
    Vec3 *dir = DS_PTR(Vec3, dir_va);
    Tree *tree = DS_PTR(Tree, world->tree);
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
    ds_ptr nodes_va;
    s32 dn;
    s32 dist;
    s32 side;
    s32 front;
    s32 eps;
    s32 c0;
    s32 c1;
    s32 farc;
    s32 nearc;

    out->node = 0;
    out->t    = 0x2000;
    zero.x    = 0;
    zero.y    = 0;
    zero.z    = 0;
    if (dir->x == zero.x && dir->y == zero.y && dir->z == zero.z) {
        return;
    }

    nodes_va = (ds_ptr)((u32)world->tree + (u32)tree->nodeOffset);
    nodes = DS_PTR(Node, nodes_va);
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
            if (mode == 1) {
                continue;
            }
            if (cur.far != 0xffff) {
                out->node = (ds_ptr)(nodes_va + (u32)cur.far * 12u);
                out->t    = cur.t[0];
                return;
            }
        }
        dist = node->a.d;
        if (node->b.w >= 0x40000000) {
            s32 axis = (s32)node->b.f.axis;
            /* ARM: ldr r1,[r7,r0,lsl #2] / ldr r0,[r1,r0,lsl #2]
             * (lines 116/119 and 123/124). Make the word (lsl #2) stride
             * explicit instead of relying on C array-index scaling. */
            if (node->b.f.positive) {
                dn = DS_FIELD_R(s32, dir_va, (u32)axis << 2);
                dist += *(s32 *)((u8 *)&rel + ((u32)axis << 2));
            } else {
                dn = -DS_FIELD_R(s32, dir_va, (u32)axis << 2);
                dist -= *(s32 *)((u8 *)&rel + ((u32)axis << 2));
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
                (++sp)->node = (u16)(front ? (node->a.f.leaf0 ? cur.node + 1 : node->right) : cur.node + 1);
            } else if (mode == front) {
                if (cur.far == 0xffff) {
                    return;
                }
                out->node = (ds_ptr)(nodes_va + (u32)cur.far * 12u);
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
                (++sp)->node = (u16)farc;
                sp->far      = cur.node;
                if (dn != 0) {
                    sp->t[0] = ts;
                }
            } else if (side == mode) {
                out->node = ds_host_to_va(node);
                out->t    = ts;
            }
            if (nearc >= 0) {
                (++sp)->node = (u16)nearc;
                sp->far      = cur.far;
                sp->t[0]     = cur.t[0];
                sp->t[1]     = *(dn != 0 ? &ts : &cur.t[1]);
            }
        }
    } while (sp >= stack);
}
