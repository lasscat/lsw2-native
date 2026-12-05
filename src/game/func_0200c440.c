/* Converted from lsw2-cpp (func_0200c440) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;
typedef struct {
    u16 v;} Ang;
typedef struct {
    Ang x, y, z;} Rot3;

typedef struct {
    u8 pad0[4];
    u8 sub[8];
    ds_ptr src;
    ds_ptr dst;
    u8 pad14[4];
    u16 flags;
    u8 pad1a[6];
    u8 draw[4];} Model;

typedef struct {
    Vec3 scale;
    Rot3 rot;
    u16 rotDirty;
    ds_ptr model;
    u8 pad18[11];
    u8 visible;
    u8 noFog;
    s8 blob;
    u16 pad26;} Slot;

typedef struct {
    u8 pad[0x30];
    u8 b30;
    u8 b31;
    u8 b32;
    u8 pad33[5];} Blob;

typedef struct {
    u8 pad0[0x1ae];
    u8 alpha;
    u8 pad1af[0x1bc - 0x1af];
    Slot slots[12];
    Blob blobs[10];} Actor;

typedef struct {
    u8 pad[0x56];
    u16 v56;} Data874;

static inline int ang_eq(const Ang *a, Ang b) {
    return a->v == b.v;
}

static inline Ang *ang_init(Ang *t, u16 v) {
    t->v = v;
    return t;
}

static inline Vec3 *v3_set(Vec3 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
    return v;
}

static inline int vec_ne(const Vec3 *a, const Vec3 *b) {
    int r;
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

void func_0200c440(ds_ptr self_va) {
    Actor *self = (self_va != 0u) ? DS_PTR(Actor, self_va) : NULL;
    ds_ptr mark;
    ds_ptr id_va;
    ds_ptr mtx_va;
    ds_ptr sc_va;
    ds_ptr cmd_va;
    ds_ptr slot_va;
    ds_ptr rot_va;
    ds_ptr model_va;
    u32 *idp;
    u32 *cmdp;
    Vec3 *scp;
    u32 i;

    func_0200c66c(self_va);
    func_02010644(self_va);
    func_0200c38c(self_va);
    mark   = ds_stack_mark();
    id_va  = ds_stack_alloc(sizeof(u32));
    mtx_va = ds_stack_alloc(9 * sizeof(s32));
    sc_va  = ds_stack_alloc(sizeof(Vec3));
    cmd_va = ds_stack_alloc(sizeof(u32));
    idp  = DS_PTR(u32, id_va);
    cmdp = DS_PTR(u32, cmd_va);
    scp  = DS_PTR(Vec3, sc_va);
    for (i = 0; i < 12; i++) {
        u32 f;
        u32 cmd;

        {
            s32 bi = self->slots[i].blob;
            if (bi == -1) {
                continue;
            }
            if (self->blobs[bi].b31 == 0 || self->blobs[bi].b30 == 0 || self->slots[i].model == 0 ||
                self->slots[i].visible == 0) {
                continue;
            }
            *idp = self->blobs[bi].b32;
        }

        NNS_G3dGeBufferOP_N(0x14, id_va, 1);
        slot_va = self_va + 0x1bc + (u32) i * 0x28;
        rot_va  = slot_va + 12;
        if (self->slots[i].rotDirty != 0) {
            func_01ffa6f8(mtx_va, rot_va);
            NNS_G3dGeBufferOP_N(0x1a, mtx_va, 9);
            {
                Ang zx, zy, zz;
                int zero = ang_eq(&self->slots[i].rot.x, *ang_init(&zx, 0)) &&
                           ang_eq(&self->slots[i].rot.y, *ang_init(&zy, 0)) &&
                           ang_eq(&self->slots[i].rot.z, *ang_init(&zz, 0));
                if (zero) {
                    self->slots[i].rotDirty = 0;
                }
            }
        }
        {
            Vec3 *scale = &self->slots[i].scale;
            Vec3 one;
            if (vec_ne(scale, v3_set(&one, 0x1000, 0x1000, 0x1000))) {
                v3_set(scp, scale->x, scale->y, scale->z);
                NNS_G3dGeBufferOP_N(0x1b, sc_va, 3);
            }
        }
        model_va = DS_FIELD_R(ds_ptr, slot_va, 0x14);
        if (DS_FIELD_R(u16, model_va, 0x18) & 1) {
            ds_ptr dst_va = DS_FIELD_R(ds_ptr, model_va, 0x10);
            ds_ptr src_va = DS_FIELD_R(ds_ptr, model_va, 0xc);
            DS_FIELD_W(s32, dst_va, 8, DS_FIELD_R(s32, src_va, 0));
            DS_FIELD_W(s32, dst_va, 24, DS_FIELD_R(s32, src_va, 4));
            DS_FIELD_W(s32, dst_va, 44, DS_FIELD_R(s32, src_va, 8));
            func_020ab958(model_va + 4);
        }
        f = 0x8000;
        if (self->slots[i].noFog != 0) {
            f = 0;
        }
        cmd = (DS_GLOBAL(Data874, data_027e0874).v56 << 24) | (f | 0x8f) | (self->alpha << 16);
        *cmdp = cmd;
        NNS_G3dGeBufferOP_N(0x29, cmd_va, 1);
        NNS_G3dDraw(model_va + 0x20);
    }
    ds_stack_restore(mark);
}
