/* Converted from lsw2-cpp (NNS_G3dDraw) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct RenderState {
    u8 data[0x188];
} RenderState;

typedef struct RenderObj {
    u32 flag;
    ds_ptr resMdl;
    ds_ptr anmMat;
    ds_ptr funcBBM;
    ds_ptr anmJnt;
    ds_ptr funcBBJ;
    ds_ptr anmVis;
    ds_ptr funcBBV;
    u8 unk20[0x3c - 0x20];
    u32 hintMatAnmExist[2];
    u32 hintJntAnmExist[2];
    u32 hintVisAnmExist[2];
} RenderObj;

enum {
    RENDEROBJ_FLAG_HINT_OBSOLETE = 0x10,
    RENDEROBJ_HINT_MAT_OFF = offsetof(RenderObj, hintMatAnmExist),
    RENDEROBJ_HINT_JNT_OFF = offsetof(RenderObj, hintJntAnmExist),
    RENDEROBJ_HINT_VIS_OFF = offsetof(RenderObj, hintVisAnmExist),
};

DS_STATIC_ASSERT(sizeof(RenderObj) == 0x54 && sizeof(RenderState) == 0x188,
                 "draw object and scratch state sizes");
DS_STATIC_ASSERT(offsetof(RenderObj, anmMat) == 0x08 && offsetof(RenderObj, anmJnt) == 0x10 &&
                     offsetof(RenderObj, anmVis) == 0x18,
                 "render-object animation pointer layout");
DS_STATIC_ASSERT(RENDEROBJ_HINT_MAT_OFF == 0x3c && RENDEROBJ_HINT_JNT_OFF == 0x44 &&
                     RENDEROBJ_HINT_VIS_OFF == 0x4c,
                 "render-object hint vector layout");

/*
 * Draws a render object. If the object's animation hint bit vectors are
 * marked stale, clears the three 8-byte vectors and rebuilds each one from
 * its attached animation (when present), then clears the stale flag.
 * Rendering runs against the global render state DS_GLOBAL(ds_ptr, NNS_G3dRS); when none is
 * installed, a 0x188-byte state is allocated on the DS scratch stack, published
 * as the global for the duration of the call, and the global is reset to NULL
 * afterwards before the stack is restored.
 */
void NNS_G3dDraw(ds_ptr obj_va) {
    RenderObj *obj = DS_PTR(RenderObj, obj_va);
    if ((obj->flag & RENDEROBJ_FLAG_HINT_OBSOLETE) == RENDEROBJ_FLAG_HINT_OBSOLETE) {
        MIi_CpuClear32(0, obj_va + RENDEROBJ_HINT_MAT_OFF, sizeof(obj->hintMatAnmExist));
        MIi_CpuClear32(0, obj_va + RENDEROBJ_HINT_JNT_OFF, sizeof(obj->hintJntAnmExist));
        MIi_CpuClear32(0, obj_va + RENDEROBJ_HINT_VIS_OFF, sizeof(obj->hintVisAnmExist));
        ds_ptr anim = obj->anmMat;
        if (anim != 0u) {
            updateHintVec_(obj_va + RENDEROBJ_HINT_MAT_OFF, anim);
        }
        anim = obj->anmJnt;
        if (anim != 0u) {
            updateHintVec_(obj_va + RENDEROBJ_HINT_JNT_OFF, anim);
        }
        anim = obj->anmVis;
        if (anim != 0u) {
            updateHintVec_(obj_va + RENDEROBJ_HINT_VIS_OFF, anim);
        }
        obj->flag &= ~RENDEROBJ_FLAG_HINT_OBSOLETE;
    }

    ds_ptr rs_va = DS_GLOBAL(ds_ptr, NNS_G3dRS);
    if (rs_va != 0u) {
        G3d_InitRenderState(rs_va, obj_va);
    } else {
        ds_ptr sp_mark = ds_stack_mark();
        rs_va = ds_stack_alloc((u32)sizeof(RenderState));
        DS_GLOBAL(ds_ptr, NNS_G3dRS) = rs_va;
        G3d_InitRenderState(rs_va, obj_va);
        DS_GLOBAL(ds_ptr, NNS_G3dRS) = 0;
        ds_stack_restore(sp_mark);
    }
}
