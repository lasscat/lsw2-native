/* Converted from lsw2-cpp (func_02073b68) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    s32 x, y;} Vec2;

typedef struct {
    u16 v;} HalfWord;

typedef struct {
    s16 f00;
    s16 f02;} ShortPair;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;} Byte4;

typedef struct {
    s32 v;} UnkVal;

typedef struct {
    u8 d[8];} Byte8;

typedef struct {
    s32 m[9];
    Vec3 pos;
    Vec3 scale;
    s16 rot[3];
    u8 pad42[2];
    u8 f44;
    u8 f45;
    u8 pad46[2];} Xform;

typedef struct {
    u8 pad0[0x28];
    Vec3 target;
    u8 pad34[0x49 - 0x34];
    u8 dirty;} Camera;

typedef struct {
    u8 pad0[8];
    u32 flags;
    u8 pad0c[0xb0 - 0xc];
    UnkVal px;
    s32 py;
    s32 pz;
    u8 padbc[0xd1 - 0xbc];
    u8 posDirty;} Obj;

typedef struct {
    u8 pad0[8];
    s32 f08;
    u8 pad0c[0x28 - 0xc];
    u8 f28[8];
    u8 f30[8];
    ds_ptr f38;
    ds_ptr f3c;
    u8 f40[0x98 - 0x40];
    ds_ptr f98;
    ds_ptr f9c;
    u8 padA0[0xa9 - 0xa0];
    u8 fA9;} Self;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline int vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

/* ARM: cmp r0,[r1,#0xb0] / strne r2,[r1,#0xb0] / strbne r0,[r1,#0xd1]. */
static inline void obj_set_x(ds_ptr o_va, UnkVal x) {
    if (DS_FIELD_R(s32, o_va, 0xB0u) != x.v) {
        DS_FIELD_W(s32, o_va, 0xB0u, x.v);
        DS_FIELD_W(u8, o_va, 0xD1u, 1u);
    }
}

enum {
    OBJ_KIND_A      = 0x1a0, /* object kinds passed to the factory func_02015138 */
    OBJ_KIND_B      = 0x1a2,
    OBJ_FLAGS_CLEAR = 0x20120, /* bits cleared in each new object's flags word (+0x8) */
    OBJ_POS_X       = -0x5a000, /* x written to each new object's position (+0xb0) */
};

/* Entry 2 of the function table data_020fec0c (src/data/main_data_020fec0c.c).
 * Sets up the object returned by func_020aaeb4: func_020a99bc(.., 0), the vector at +0x28 is
 * replaced by (0, 0, -0x1000) when it differs (setting the byte at +0x49, the same compare/copy/flag
 * pattern as func_0207d394), then func_020a019c with (0, 0, 0x1e000) and func_020a0440 with 0x1000.
 * Initialises the members of self at +0x30 and +0x40 and runs a fixed sequence of engine calls.
 * Only when self->f08 is 0: func_020ac278, G3X_SetClearColor, the member at +0x28 (with func_02054c80 and
 * offset (0, -0x20000)) and the two sub-objects at +0x38/+0x3c.
 * Always: sets self->fA9 and creates two objects through func_02015138 from a 0x48-byte record
 * (only its fields from +0x24 on are written here), storing them at +0x98/+0x9c; each gets its
 * position x set (dirty byte +0xd1 when it changed), flag bits cleared and func_02001990(obj, 0).
 * Finally func_02074704(self, 0). x1/x2 stay separate locals: one shared local gives the wrong
 * stack-slot order for the by-value copies. */
void func_02073b68(ds_ptr self_va) {
    Self *self = (self_va != 0u) ? DS_PTR(Self, self_va) : NULL;
    /* Frozen ARM byte offsets: self+0x28 / +0x30 / +0x40 (no offsetof). */
    ds_ptr f28_va = self_va + 0x28u;
    ds_ptr f30_va = self_va + 0x30u;
    ds_ptr f40_va = self_va + 0x40u;
    ds_ptr mark;
    ds_ptr eye_va;
    ds_ptr out_va;
    ds_ptr pair_va;
    ds_ptr ofs_va;
    ds_ptr xf1_va;
    ds_ptr xf2_va;
    Vec3 *eye;
    ShortPair *pair;
    Vec2 *ofs;
    Xform *xf1;
    Xform *xf2;
    Vec3 target;
    UnkVal uv;
    Byte4 bytes;
    UnkVal x1;
    UnkVal x2;
    const Vec3 *pv;
    ds_ptr cam_va;

    mark    = ds_stack_mark();
    eye_va  = ds_stack_alloc((u32)sizeof(Vec3));
    out_va  = ds_stack_alloc((u32)sizeof(Byte8));
    pair_va = ds_stack_alloc((u32)sizeof(ShortPair));
    ofs_va  = ds_stack_alloc((u32)sizeof(Vec2));
    xf1_va  = ds_stack_alloc((u32)sizeof(Xform));
    xf2_va  = ds_stack_alloc((u32)sizeof(Xform));
    eye  = DS_PTR(Vec3, eye_va);
    pair = DS_PTR(ShortPair, pair_va);
    ofs  = DS_PTR(Vec2, ofs_va);
    xf1  = DS_PTR(Xform, xf1_va);
    xf2  = DS_PTR(Xform, xf2_va);

    func_020a99bc(game_camera_get(), 0);
    target.x = 0;
    target.y = 0;
    target.z = -0x1000;
    pv       = &target;
    cam_va   = game_camera_get();
    if (vec_ne(&DS_PTR(Camera, cam_va)->target, pv)) {
        vec_set(&DS_PTR(Camera, cam_va)->target, pv);
        DS_FIELD_W(u8, cam_va, 0x49u, 1u);
    }
    eye->x = 0;
    eye->y = 0;
    eye->z = 0x1e000;
    func_020a019c(game_camera_get(), eye_va);
    uv.v = 0x1000;
    game_camera_update(game_camera_get(), uv.v, DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2Au));

    func_020534f4(f30_va, 1, 2, DS_FIELD_R(u16, DS_ADDR(data_020ee020), 2u));
    func_0205365c(f30_va, 0);
    func_02065600(f40_va, 4);
    func_02065658(f40_va, f30_va);
    func_0206574c(f40_va, 3, -1);
    func_0206653c(1, 0, 1, 3, 7, 7, 0);
    game_state_push_slot(1);
    func_02055a18(0x8f9, 4, 3, 3, 6, 15);
    game_state_pop_slot();

    if (self->f08 == 0) {
        func_020ac278(DS_ADDR(data_027e0874), 5, 0);
        G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
        func_020534f4(f28_va, 0, 1, DS_FIELD_R(u16, DS_ADDR(data_020ee020), 0u));
        func_0205365c(f28_va, 0);
        pair->f00  = 0;
        pair->f02  = 0;
        bytes.f00 = 0;
        bytes.f01 = 0;
        bytes.f02 = 0;
        bytes.f03 = 0;
        DS_UNUSED(bytes);
        func_02054c80(out_va, f28_va, 0x1399, 0, 1, 0x20, 0x20, 0xe0, pair_va, 0);
        ofs->x = 0;
        ofs->y = -0x20000;
        func_020536ec((s32)f28_va, ofs_va);
        func_0206d6cc(self->f38);
        func_0206d7fc(self->f38, 1);
        func_0206d6cc(self->f3c);
        func_0206d7fc(self->f3c, 1);
        func_020b90e4(0, 0xff);
    }

    self->fA9   = 1;
    xf1->pos.x   = 0;
    xf1->pos.y   = 0;
    xf1->pos.z   = 0;
    xf1->scale.x = 0x1000;
    xf1->scale.y = 0x1000;
    xf1->scale.z = 0x1000;
    xf1->rot[0]  = 0;
    xf1->rot[1]  = 0;
    xf1->rot[2]  = 0;
    xf1->f44     = 1;
    xf1->f45     = 1;
    self->f98   = func_02015138(OBJ_KIND_A, 0, xf1_va);
    x1.v        = OBJ_POS_X;
    obj_set_x(self->f98, x1);
    DS_FIELD_W(u32, self->f98, 0x8u,
               DS_FIELD_R(u32, self->f98, 0x8u) & ~OBJ_FLAGS_CLEAR);
    func_02001990(self->f98, 0);

    xf2->pos.x   = 0;
    xf2->pos.y   = 0;
    xf2->pos.z   = 0;
    xf2->scale.x = 0x1000;
    xf2->scale.y = 0x1000;
    xf2->scale.z = 0x1000;
    xf2->rot[0]  = 0;
    xf2->rot[1]  = 0;
    xf2->rot[2]  = 0;
    xf2->f44     = 1;
    xf2->f45     = 1;
    self->f9c   = func_02015138(OBJ_KIND_B, 0, xf2_va);
    x2.v        = OBJ_POS_X;
    obj_set_x(self->f9c, x2);
    DS_FIELD_W(u32, self->f9c, 0x8u,
               DS_FIELD_R(u32, self->f9c, 0x8u) & ~OBJ_FLAGS_CLEAR);
    func_02001990(self->f9c, 0);

    func_02074704(self_va, 0);
    ds_stack_restore(mark);
}
