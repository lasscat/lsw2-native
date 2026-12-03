/* Converted from lsw2-cpp (G3d_InitRenderState) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct ResMdl {
    u32 size;                 /* 0x00 */
    u32 ofsSbc;               /* 0x04 */
    u32 ofsMat;               /* 0x08 */
    u32 ofsShp;               /* 0x0c */
    u32 ofsEvpMtx;            /* 0x10 */
    u8 sbcBufSize;            /* 0x14 */
    u8 scalingRule;           /* 0x15 */
    u8 texMtxMode;            /* 0x16 */
    u8 numNode;               /* 0x17 */
    u8 numMat;                /* 0x18 */
    u8 numShp;                /* 0x19 */
    u8 firstUnusedMtxStackID; /* 0x1a */
    u8 dummy_;                /* 0x1b */
    s32 posScale;             /* 0x1c */
    s32 invPosScale;          /* 0x20 */
    u8 pad[0x1c];             /* 0x24 */
    u8 nodeInfo[1];           /* 0x40 */
} ResMdl;

typedef struct RenderObjPrefix {
    u32 flag;       /* 0x00: option bits copied to RS::flag */
    ds_ptr resMdl;  /* 0x04: ResMdl base address (NDS va) */
    u8 pad08[0x18]; /* 0x08 */
    ds_ptr cbFunc;  /* 0x20: SBC command callback (NDS fn va, may be 0) */
    u8 cbCmd;       /* 0x24: callback slot index */
    u8 cbTiming;    /* 0x25 */
    u8 pad26[2];
    ds_ptr cbInitFunc; /* 0x28: init callback (NDS fn va, may be 0) */
    ds_ptr ptrUser;    /* 0x2c */
    ds_ptr ptrUserSbc; /* 0x30: user SBC stream (NDS va, 0 = model stream) */
} RenderObjPrefix;

/*
 * 0x188-byte render state. Every pointer/callback slot is a 32-bit NDS
 * address (ds_ptr) so the in-arena layout matches the ARM9 object exactly:
 * cbVecFunc holds 32 word slots at 0x0c..0x8c, cbVecTiming follows at 0x8c.
 */
typedef struct RS {
    ds_ptr c;             /* 0x00: SBC command stream */
    ds_ptr pRenderObj;    /* 0x04: originating RenderObj */
    u32 flag;             /* 0x08 */
    ds_ptr cbVecFunc[32]; /* 0x0c..0x8c: per-command callbacks */
    u8 cbVecTiming[32];   /* 0x8c..0xac */
    u8 pad_ac[0x18];      /* 0xac */
    u32 unk_c4;           /* 0xc4 */
    u8 pad_c8[0xc];       /* 0xc8 */
    ds_ptr pResNodeInfo;  /* 0xd4: resMdl + 0x40 */
    ds_ptr pResMat;       /* 0xd8: resMdl + ofsMat */
    ds_ptr pResShp;       /* 0xdc: resMdl + ofsShp */
    s32 posScale;         /* 0xe0 */
    s32 invPosScale;      /* 0xe4 */
    ds_ptr funcJntScale;  /* 0xe8: G3d_gScaleHandlers[scalingRule] */
    ds_ptr funcJntMtx;    /* 0xec: G3d_gSRTTransformHandlers[scalingRule] */
    ds_ptr funcTexMtx;    /* 0xf0: G3d_gTextureHandlers[texMtxMode] */
    u8 pad_f4[0x188 - 0xf4];
} RS;

/* sizeof(RS) feeds the MIi_CpuClearFast size argument (392 = 0x188). */
DS_STATIC_ASSERT(sizeof(RS) == 0x188, "RS must stay 0x188 bytes");
DS_STATIC_ASSERT(offsetof(RS, flag) == 0x08 && offsetof(RS, cbVecFunc) == 0x0c &&
                     offsetof(RS, cbVecTiming) == 0x8c && offsetof(RS, unk_c4) == 0xc4,
                 "RS flag and callback layout");
DS_STATIC_ASSERT(offsetof(RS, pResNodeInfo) == 0xd4 && offsetof(RS, funcTexMtx) == 0xf0,
                 "RS resource and handler layout");
DS_STATIC_ASSERT(offsetof(RenderObjPrefix, cbFunc) == 0x20 &&
                     offsetof(RenderObjPrefix, cbCmd) == 0x24 &&
                     offsetof(RenderObjPrefix, cbTiming) == 0x25 &&
                     offsetof(RenderObjPrefix, cbInitFunc) == 0x28 &&
                     offsetof(RenderObjPrefix, ptrUserSbc) == 0x30,
                 "render-object callback and SBC layout");

enum {
    SBC_CALLBACK_SLOTS = 0x20, /* entries in RS::cbVecFunc (0x0c..0x8c) */
    RS_FLAG_INIT = 0x1,        /* initial RS::flag value */
    OBJ_OPT_0 = 0x1,           /* RenderObj::flag option bits, copied to RS */
    OBJ_OPT_1 = 0x2,
    OBJ_OPT_2 = 0x4,
    OBJ_OPT_3 = 0x8,
    RS_OPT_0 = 0x80, /* RS::flag bits mirroring OBJ_OPT_0..3 */
    RS_OPT_1 = 0x100,
    RS_OPT_2 = 0x200,
    RS_OPT_3 = 0x400,
};

/*
 * Prepares a render state for drawing one render object, then runs its
 * SBC (structure byte code) program.
 * 1. Zero the whole 0x188-byte state; set flag and the word at 0xc4 to 1.
 * 2. Command stream: the object's user SBC if set, else the model's own SBC
 *    (model base + ofsSbc).
 * 3. Cache model sections (node info at +0x40, materials, shapes), the
 *    per-model handler tables indexed by the model's scaling rule and
 *    texture-matrix mode, and the position scale pair.
 * 4. Install the object's single command callback if its command index is
 *    within the callback table.
 * 5. Mirror the object's four option bits into RS::flag, run the object's
 *    init callback, execute the SBC, then clear the object's option bit 0.
 */
void G3d_InitRenderState(ds_ptr rs_va, ds_ptr obj_va) {
    RS *rs = DS_PTR(RS, rs_va);
    MIi_CpuClearFast(0, rs_va, sizeof(RS));
    rs->unk_c4 = 1;
    rs->flag = RS_FLAG_INIT;

    RenderObjPrefix *obj = DS_PTR(RenderObjPrefix, obj_va);
    ds_ptr sbc = obj->ptrUserSbc;
    if (sbc == 0u) {
        ds_ptr mdl_va = obj->resMdl;
        sbc = mdl_va + DS_PTR(ResMdl, mdl_va)->ofsSbc;
    }
    rs->c = sbc;
    rs->pRenderObj = obj_va;
    rs->pResNodeInfo = obj->resMdl + (u32)offsetof(ResMdl, nodeInfo);
    ds_ptr mdl_va = obj->resMdl;
    rs->pResMat = mdl_va + DS_PTR(ResMdl, mdl_va)->ofsMat;
    mdl_va = obj->resMdl;
    rs->pResShp = mdl_va + DS_PTR(ResMdl, mdl_va)->ofsShp;
    u8 index = DS_PTR(ResMdl, obj->resMdl)->scalingRule;
    rs->funcJntScale = DS_FIELD_R(ds_ptr, DS_ADDR(G3d_gScaleHandlers), index * 4u);
    index = DS_PTR(ResMdl, obj->resMdl)->scalingRule;
    rs->funcJntMtx = DS_FIELD_R(ds_ptr, DS_ADDR(G3d_gSRTTransformHandlers), index * 4u);
    index = DS_PTR(ResMdl, obj->resMdl)->texMtxMode;
    rs->funcTexMtx = DS_FIELD_R(ds_ptr, DS_ADDR(G3d_gTextureHandlers), index * 4u);
    rs->posScale = DS_PTR(ResMdl, obj->resMdl)->posScale;
    rs->invPosScale = DS_PTR(ResMdl, obj->resMdl)->invPosScale;

    ds_ptr callback = obj->cbFunc;
    if (callback != 0u) {
        u8 command = obj->cbCmd;
        if (command < SBC_CALLBACK_SLOTS) {
            rs->cbVecFunc[command] = callback;
            command = obj->cbCmd;
            rs->cbVecTiming[command] = obj->cbTiming;
        }
    }

    if (obj->flag & OBJ_OPT_0) {
        rs->flag |= RS_OPT_0;
    }
    if (obj->flag & OBJ_OPT_1) {
        rs->flag |= RS_OPT_1;
    }
    if (obj->flag & OBJ_OPT_2) {
        rs->flag |= RS_OPT_2;
    }
    if (obj->flag & OBJ_OPT_3) {
        rs->flag |= RS_OPT_3;
    }

    ds_ptr init_callback = obj->cbInitFunc;
    if (init_callback != 0u) {
        DS_ICALL(init_callback, void (*)(ds_ptr), rs_va);
    }

    G3d_RenderSBCCommands(rs_va);
    obj->flag &= ~(u32)OBJ_OPT_0;
}
