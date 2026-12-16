/* Converted from lsw2-cpp (func_0207ce0c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    FX32_SHIFT = 12,
    FX32_ONE   = 0x1000
};
enum {
    NODE_ALLOC_SIZE = 0x1bc
};

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    u8 pad[0x24];
    Vec3 pos;
    Vec3 scale;
    s16 r0;
    s16 r1;
    s16 r2;
    u8 gap[2];
    u8 f44;
    u8 f45;
} Cfg;

typedef struct Node0207ce0c {
    ds_ptr vtable;
    u8 pad_04[0xac];
    Vec3 pos;
    Vec3 scale;
    u8 pad_c8[9];
    u8 dirty;
} Node0207ce0c;

typedef struct {
    s32 id;
    u8 pad[4];
} IdEntry;

typedef struct {
    u8 size;
    u8 pad[7];
} SizeEntry;

typedef struct Obj0207ce0c {
    u8 pad_00[0x2c];
    u32 kind;
    u8 pad_30[0x10];
    u8 sub[0x60];
    s32 fa0;
    u8 pad_a4[0xc];
    ds_ptr node;
} Obj0207ce0c;

static inline void vec_init(Vec3 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline s32 vec_ne(const Vec3 *a, const Vec3 *b) {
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

static inline void node_set_scale(ds_ptr n, const Vec3 *v) {
    Node0207ce0c *nn = DS_PTR(Node0207ce0c, n);

    if (vec_ne(&nn->scale, v)) {
        vec_set(&nn->scale, v);
        nn->dirty = 1;
    }
}

static inline void node_set_pos(ds_ptr n, const Vec3 *v) {
    Node0207ce0c *nn = DS_PTR(Node0207ce0c, n);

    if (vec_ne(&nn->pos, v)) {
        vec_set(&nn->pos, v);
        nn->dirty = 1;
    }
}

/*
 * Updates self->sub from a value looked up for self->kind (replaced by byte
 * 0x8d1 of data_02106d90 when bit 0x40 of DS_GLOBAL(s32, data_027e02a8) is set).
 * If that value is nonzero, allocates and constructs a node (model id from
 * data_020ff1dc), calls its slot 0x24 method twice with value-dependent ids,
 * then gives it a uniform scale (integer byte from data_020ff1e0 converted to
 * fx32) and a fixed fx32 position (-120, -100, -300). Changing either vector
 * marks the node dirty.
 */
void func_0207ce0c(ds_ptr self) {
    Obj0207ce0c *o = DS_PTR(Obj0207ce0c, self);
    s32 level;
    Vec3 pos;
    Vec3 scale;
    const Vec3 *v;
    ds_ptr mem;
    ds_ptr node;

    level = func_0208c72c(DS_ADDR(data_02104dc4), (u32) o->kind);
    if ((DS_GLOBAL(s32, data_027e02a8) & 0x40) != 0) {
        level = (s32) DS_PTR(u8, DS_ADDR(data_02106d90))[0x8d1];
    }
    func_0206574c(ds_host_to_va(o->sub), 0xc, -1);
    func_020661b4((s32) ds_host_to_va(o->sub), level);
    o->fa0 = func_02065be8(ds_host_to_va(o->sub), o->fa0, 0x28, 0xa6,
                           game_text_decode_string(0x241), 1);
    if (level == 0) {
        return;
    }
    mem = func_0205e80c((u32) NODE_ALLOC_SIZE, 3u, 4);
    if (mem != 0u) {
        Cfg *cfg;
        ds_ptr mark = ds_stack_mark();
        ds_ptr cfg_va = ds_stack_alloc((u32) sizeof(Cfg));

        cfg = DS_PTR(Cfg, cfg_va);
        cfg->pos.x = 0;
        cfg->pos.y = 0;
        cfg->pos.z = 0;
        cfg->scale.x = FX32_ONE;
        cfg->scale.y = FX32_ONE;
        cfg->scale.z = FX32_ONE;
        cfg->r0 = 0;
        cfg->r1 = 0;
        cfg->r2 = 0;
        cfg->f44 = 1;
        cfg->f45 = 1;
        mem = func_0200ff50(mem, 4,
                            DS_PTR(IdEntry, DS_ADDR(data_020ff1dc))[o->kind].id,
                            0, (s32) cfg_va);
        ds_stack_restore(mark);
    }
    o->node = mem;
    if (level == 10) {
        DS_VCALL(o->node, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                 o->node, 0xf4, 0, 1, 0);
        DS_VCALL(o->node, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                 o->node, 0x89, 0, 1, 0);
    } else {
        DS_VCALL(o->node, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                 o->node, level + 0xe3, 0, 1, 0);
        DS_VCALL(o->node, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                 o->node, level + 0x78, 0, 1, 0);
    }
    node = o->node;
    {
        s32 ss = DS_PTR(SizeEntry, DS_ADDR(data_020ff1e0))[o->kind].size << FX32_SHIFT;
        vec_init(&scale, ss, ss, ss);
    }
    v = &scale;
    node_set_scale(node, v);
    vec_init(&pos, -0x78000, -0x64000, -0x12c000);
    node = o->node;
    v = &pos;
    node_set_pos(node, v);
}
