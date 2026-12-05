/* Converted from lsw2-cpp (func_0208bbd8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct Node {
    u8 pad_00[0x8];
    u32 flags;
    u8 pad_0c[0xb0 - 0xc];
    Vec3 pos;
    s32 sx;
    s32 sy;
    u8 pad_c4[0xd1 - 0xc4];
    u8 dirty;
    u8 pad_d2[0xdc - 0xd2];
    s32 dc;
    s32 e0;
    s32 e4;
    s32 e8;
    u8 pad_ec[0xf5 - 0xec];
    u8 f5;} Node;

typedef struct {
    u8 name[4];
    u16 id;} Entry;

typedef struct Obj {
    u8 pad_00[0x64];
    ds_ptr a;
    ds_ptr b;} Obj;

/* Frozen ARM field byte offsets inside Node (r1/r2/r6/r7 base):
 * flags +0x08, pos +0xb0, sx +0xbc, sy +0xc0, dirty +0xd1,
 * dc +0xdc, e0 +0xe0, e4 +0xe4, e8 +0xe8, f5 +0xf5. */
enum {
    NODE_FLAGS = 0x08,
    NODE_SX    = 0xbc,
    NODE_SY    = 0xc0,
    NODE_DIRTY = 0xd1,
    NODE_DC    = 0xdc,
    NODE_E0    = 0xe0,
    NODE_E4    = 0xe4,
    NODE_E8    = 0xe8,
    NODE_F5    = 0xf5
};

static inline int vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void node_set_pos(Node *n, const Vec3 *v) {
    if (vec_ne(&n->pos, v)) {
        vec_set(&n->pos, v);
        n->dirty = 1;
    }
}

static inline void node_sx(ds_ptr n, s32 v) {
    if (DS_FIELD_R(s32, n, (u32) NODE_SX) != v) {
        DS_FIELD_W(s32, n, (u32) NODE_SX, v);
        DS_FIELD_W(u8, n, (u32) NODE_DIRTY, 1u);
    }
}

static inline void node_sy(ds_ptr n, s32 v) {
    if (DS_FIELD_R(s32, n, (u32) NODE_SY) != v) {
        DS_FIELD_W(s32, n, (u32) NODE_SY, v);
        DS_FIELD_W(u8, n, (u32) NODE_DIRTY, 1u);
    }
}

/*
 * Fills self's two child nodes (0x64 and 0x68). Each node gets a freshly
 * allocated mesh (MESH_SIZE) and material (MAT_SIZE, PAL_COUNT colours
 * copied from palette data by func_0205aa74), then is built by
 * func_020199d0. Node 1 uses the name and palette id of DS_GLOBAL(Entry, data_020f024c);
 * node 2 uses a generated mesh fed by resource NODE2_RES_ID and palette
 * NODE2_PAL_ID. The setters mark a node dirty (0xd1) only when a value
 * changes. Values are 20.12 fixed point: node 1 gets 32.0 / 32.0 in
 * sx/sy and e4/e8 at (60, 106), node 2 gets 128.0 / 32.0 at (142, 122).
 * Both nodes then get func_0201a38c(node, 3) and lose flags bit 0.
 */
enum {
    MESH_SIZE    = 0x2c,
    MAT_SIZE     = 0xc,
    NODE_SIZE    = 0xf8,
    PAL_COUNT    = 0x10,
    FX_32        = 0x20000,
    FX_128       = 0x80000,
    NODE1_X      = 0x3c000,
    NODE1_Y      = 0x6a000,
    NODE2_X      = 0x8e000,
    NODE2_Y      = 0x7a000,
    NODE2_RES_ID = 0x1273,
    NODE2_PAL_ID = 0x1276,
};

void func_0208bbd8(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    ds_ptr mesh;
    ds_ptr mat;
    ds_ptr n;
    Vec3 pos;
    Vec3 pos2;
    const Vec3 *src;
    s32 pal_val;

    mesh = func_0205e80c(MESH_SIZE, 3, 4);
    if (mesh != 0u) {
        mesh = func_0205a018(mesh, (s32) DS_ADDR(data_020f024c), 1);
    }
    func_0205a060(mesh);
    mat = func_0205e80c(MAT_SIZE, 3, 4);
    if (mat != 0u) {
        mat = func_0205a96c(mat, PAL_COUNT);
    }
    pal_val = (s32) func_0205ab44((u16) DS_GLOBAL(Entry, data_020f024c).id);
    func_0205aa74(mat, pal_val);
    func_0205a9ec(mat);
    n = func_0205e80c(NODE_SIZE, 3, 4);
    if (n != 0u) {
        n = func_020199d0(n, 0, (s32) mesh, (s32) mat);
    }
    self->a = n;
    node_sx(n, FX_32);
    node_sy(n, FX_32);
    DS_FIELD_W(s32, n, (u32) NODE_DC, 0);
    DS_FIELD_W(s32, n, (u32) NODE_E0, 0);
    DS_FIELD_W(s32, n, (u32) NODE_E4, FX_32);
    DS_FIELD_W(s32, n, (u32) NODE_E8, FX_32);
    DS_FIELD_W(u8, n, (u32) NODE_F5, 1u);
    pos.x       = NODE1_X;
    pos.y       = NODE1_Y;
    pos.z       = 0;
    src         = &pos;
    node_set_pos(DS_PTR(Node, self->a), src);
    func_0201a38c(self->a, 3);
    DS_FIELD_W(u32, self->a, (u32) NODE_FLAGS,
               DS_FIELD_R(u32, self->a, (u32) NODE_FLAGS) & ~1u);

    mesh = func_0205e80c(MESH_SIZE, 3, 4);
    if (mesh != 0u) {
        mesh = func_02059fb4(mesh, 0x80, 0x140, 3);
    }
    func_02059efc(func_0205ab1c(NODE2_RES_ID), DS_FIELD_R(ds_ptr, mesh, 0u));
    func_0205ab6c(NODE2_RES_ID);
    func_0205a3a0(mesh, 0x80, 0x20, 10);
    func_0205a060(mesh);
    mat = func_0205e80c(MAT_SIZE, 3, 4);
    if (mat != 0u) {
        mat = func_0205a96c(mat, PAL_COUNT);
    }
    func_0205aa74(mat, (s32) func_0205ab44(NODE2_PAL_ID));
    func_0205a9ec(mat);
    n = func_0205e80c(NODE_SIZE, 3, 4);
    if (n != 0u) {
        n = func_020199d0(n, 0, (s32) mesh, (s32) mat);
    }
    self->b = n;
    node_sx(n, FX_128);
    node_sy(n, FX_32);
    DS_FIELD_W(s32, n, (u32) NODE_DC, 0);
    DS_FIELD_W(s32, n, (u32) NODE_E0, 0);
    DS_FIELD_W(s32, n, (u32) NODE_E4, FX_128);
    DS_FIELD_W(s32, n, (u32) NODE_E8, FX_32);
    DS_FIELD_W(u8, n, (u32) NODE_F5, 1u);
    pos2.x      = NODE2_X;
    pos2.y      = NODE2_Y;
    pos2.z      = 0;
    src         = &pos2;
    node_set_pos(DS_PTR(Node, self->b), src);
    func_0201a38c(self->b, 3);
    DS_FIELD_W(u32, self->b, (u32) NODE_FLAGS,
               DS_FIELD_R(u32, self->b, (u32) NODE_FLAGS) & ~1u);
}
