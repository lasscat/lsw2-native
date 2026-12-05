/* Converted from lsw2-cpp (func_02019c18) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    s32 m[12];} Mtx43;

typedef struct {
    u8 pad0[0xfc];
    u32 flag;               /* 0xFC */
    u8 pad100[0x240 - 0x100];
    Vec3 camPos;            /* 0x240 */
    Vec3 camUp;             /* 0x24C */
    Vec3 camTarget;         /* 0x258 */} Glb;

typedef struct {
    u8 pad0[0x8c];
    s32 rot[9];             /* 0x8C */
    Vec3 trans;             /* 0xB0 */
    Vec3 scale;             /* 0xBC */
    u16 ang[4];             /* 0xC8 */
    u8 rotDirty;            /* 0xD0 */
    u8 rotChanged;          /* 0xD1 */
    u8 padD2[0xf5 - 0xd2];
    u8 screenSpace;            /* 0xF5 */
    u8 billboard;           /* 0xF6 */} Obj;

/* Geometry-engine command ids (DS hardware) and the parameters used here. */
enum {
    GE_OP_MTX_MODE     = 0x10,
    GE_OP_MTX_PUSH     = 0x11,
    GE_OP_MTX_POP      = 0x12,
    GE_OP_MTX_IDENTITY = 0x15,
    GE_OP_MTX_LOAD_4x3 = 0x17,
};

enum {
    MTX_MODE_PROJECTION      = 0,
    MTX_MODE_POSITION_VECTOR = 2,
    FX32_ONE                 = 0x1000,
    SCREEN_W_FX              = 0x100000, /* 256 pixels, fx32 */
    SCREEN_H_FX              = 0xc0000,  /* 192 pixels, fx32 */
    /* DS_GLOBAL(Glb, NNS_G3dGlb).flag bits cleared when the cached matrices go stale. */
    GLB_FLAGS_PROJ_CHANGED   = 0x50,
    GLB_FLAGS_CAMERA_CHANGED = 0xe8,
    GLB_FLAGS_BASE_CHANGED   = 0xa4,
};

/* Frozen ARM field byte offsets on Obj; explicit constants keep the call set unchanged. */
enum {
    OBJ_ROT       = 0x8C,
    OBJ_TRANS     = 0xB0,
    OBJ_SCALE     = 0xBC,
    OBJ_ANG       = 0xC8,
    MTX_TAIL_WORD = 0x24  /* &m.m[9] = 9 * 4 */
};

static inline void GeMtxMode(s32 mode) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr x_va = ds_stack_alloc((u32)sizeof(s32));
    s32 *x = DS_PTR(s32, x_va);
    *x = mode;
    NNS_G3dGeBufferOP_N(GE_OP_MTX_MODE, x_va, 1);
    ds_stack_restore(mark);
}

static inline void VecCopy(const Vec3 *s, Vec3 *d) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void GlbLookAt(const Vec3 *camPos, const Vec3 *camUp, const Vec3 *target) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr camPos_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr camUp_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr target_va = ds_stack_alloc((u32)sizeof(Vec3));
    Glb *glb = DS_PTR(Glb, DS_ADDR(NNS_G3dGlb));
    VecCopy(camPos, DS_PTR(Vec3, camPos_va));
    VecCopy(camUp, DS_PTR(Vec3, camUp_va));
    VecCopy(target, DS_PTR(Vec3, target_va));
    VecCopy(DS_PTR(Vec3, camPos_va), &glb->camPos);
    VecCopy(DS_PTR(Vec3, camUp_va), &glb->camUp);
    VecCopy(DS_PTR(Vec3, target_va), &glb->camTarget);
    G3i_LookAt_(camPos_va, camUp_va, target_va, 0, DS_ADDR(data_027e0c60));
    glb->flag &= ~GLB_FLAGS_CAMERA_CHANGED;
    ds_stack_restore(mark);
}

static inline void GePopMtx(s32 n) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr x_va = ds_stack_alloc((u32)sizeof(s32));
    s32 *x = DS_PTR(s32, x_va);
    *x = n;
    NNS_G3dGeBufferOP_N(GE_OP_MTX_POP, x_va, 1);
    ds_stack_restore(mark);
}

/* Loads the object's base scale, translation and rotation (rebuilding the rotation
 * matrix from its angles when marked dirty) into the global state, flushes it and
 * draws the textured quad. */
static inline void DrawObj(ds_ptr obj_va) {
    Obj *obj = DS_PTR(Obj, obj_va);
    func_020c4304(obj_va + (u32)OBJ_SCALE);
    func_020c42dc(obj_va + (u32)OBJ_TRANS);
    if (obj->rotDirty) {
        obj->rotChanged = 1;
        obj->rotDirty   = 0;
        func_01ffa6f8(obj_va + (u32)OBJ_ROT, obj_va + (u32)OBJ_ANG);
    }
    MI_Copy36B(obj_va + (u32)OBJ_ROT, DS_ADDR(data_027e0cd0));
    DS_GLOBAL(Glb, NNS_G3dGlb).flag &= ~GLB_FLAGS_BASE_CHANGED;
    func_020c4234();
    func_02019f74(obj_va);
}

/* Draws an object's textured quad in one of three ways:
 * - billboard: a 4x3 matrix from the template DS_GLOBAL(Mtx43, data_020e5d38) with the object's position
 *   transformed into camera space as translation and scale.x / scale.y on the diagonal,
 *   loaded directly as the position matrix;
 * - screenSpace: pushes the projection, sets a 256x192 orthographic projection and a
 *   camera at the origin, draws with the object's base transform, then pops and restores
 *   the projection and camera matrices from the current camera;
 * - otherwise: draws with the object's base transform under the current camera. */
void func_02019c18(ds_ptr obj_va) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    if (obj->billboard) {
        ds_ptr mark = ds_stack_mark();
        ds_ptr m_va = ds_stack_alloc((u32)sizeof(Mtx43));
        Mtx43 *m = DS_PTR(Mtx43, m_va);
        *m = DS_GLOBAL(Mtx43, data_020e5d38);
        func_01ffac98(func_020ace3c(func_020aaea8() + 0x4c),
                      obj_va + (u32)OBJ_TRANS, m_va + (u32)MTX_TAIL_WORD);
        m->m[0] = obj->scale.x;
        m->m[4] = obj->scale.y;
        GeMtxMode(MTX_MODE_POSITION_VECTOR);
        NNS_G3dGeBufferOP_N(GE_OP_MTX_LOAD_4x3, m_va, 12);
        func_02019f74(obj_va);
        ds_stack_restore(mark);
        return;
    }
    if (obj->screenSpace) {
        GeMtxMode(MTX_MODE_PROJECTION);
        NNS_G3dGeBufferOP_N(GE_OP_MTX_PUSH, 0u, 0);
        G3i_OrthoW_(0, SCREEN_H_FX, 0, SCREEN_W_FX, FX32_ONE, -FX32_ONE, FX32_ONE, 0, DS_ADDR(data_027e0c1c));
        DS_GLOBAL(Glb, NNS_G3dGlb).flag &= ~GLB_FLAGS_PROJ_CHANGED;
        {
            Vec3 pos    = {0, 0, 0};
            Vec3 up     = DS_GLOBAL(Vec3, data_020e5d2c);
            Vec3 target = DS_GLOBAL(Vec3, data_020e5d20);
            GlbLookAt(&pos, &up, &target);
        }
        GeMtxMode(MTX_MODE_POSITION_VECTOR);
        NNS_G3dGeBufferOP_N(GE_OP_MTX_IDENTITY, 0u, 0);
        DrawObj(obj_va);
        GeMtxMode(MTX_MODE_PROJECTION);
        GePopMtx(1);
        GeMtxMode(MTX_MODE_POSITION_VECTOR);
        MI_Copy64B(func_020acf58(func_020aaea8() + 0x4c), DS_ADDR(data_027e0c1c));
        DS_GLOBAL(Glb, NNS_G3dGlb).flag &= ~GLB_FLAGS_PROJ_CHANGED;
        MTX_Copy44To43_(func_020ace3c(func_020aaea8() + 0x4c), DS_ADDR(data_027e0c60));
        DS_GLOBAL(Glb, NNS_G3dGlb).flag &= ~GLB_FLAGS_CAMERA_CHANGED;
    } else {
        GeMtxMode(MTX_MODE_POSITION_VECTOR);
        DrawObj(obj_va);
    }
}
