/* Converted from lsw2-cpp (getJntSRTAnmResult_) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef s32 fx32;
typedef s32 BOOL;

typedef struct VecFx32 {
    fx32 x, y, z;} VecFx32;

typedef union MtxFx33 {
    struct {
        fx32 _00, _01, _02;
        fx32 _10, _11, _12;
        fx32 _20, _21, _22;
    };
    fx32 m[3][3];
    fx32 a[9];
} MtxFx33;

typedef struct NNSG3dJntAnmResult {
    u32 flag;
    VecFx32 scale;
    VecFx32 scaleEx0;
    VecFx32 scaleEx1;
    MtxFx33 rot;
    VecFx32 trans;} NNSG3dJntAnmResult;

typedef struct NNSG3dResAnmHeader {
    u8 category0;
    u8 revision;
    u16 category1;} NNSG3dResAnmHeader;

typedef struct NNSG3dResJntAnm {
    NNSG3dResAnmHeader anmHeader;
    u16 numFrame;
    u16 numNode;
    u32 annFlag;
    u32 ofsRot3;
    u32 ofsRot5;
    u16 ofsTag[1];} NNSG3dResJntAnm;

typedef void (*NNSG3dGetJointScale)(NNSG3dJntAnmResult *pResult, const fx32 *p, const u8 *cmd, u32 srtflag);

enum {
    FX32_SHIFT               = 12,
    FX32_DEC_MASK            = 0xfff,
    ANM_OPTION_INTERPOLATION = 0x1,

    SRTINFO_IDENTITY   = 0x0001,
    SRTINFO_TRANS_ZERO = 0x0002,
    SRTINFO_TRANS_MDL  = 0x0004,
    SRTINFO_TX_CONST   = 0x0008,
    SRTINFO_TY_CONST   = 0x0010,
    SRTINFO_TZ_CONST   = 0x0020,
    SRTINFO_ROT_ZERO   = 0x0040,
    SRTINFO_ROT_MDL    = 0x0080,
    SRTINFO_ROT_CONST  = 0x0100,
    SRTINFO_SCALE_ONE  = 0x0200,
    SRTINFO_SCALE_MDL  = 0x0400,
    SRTINFO_SX_CONST   = 0x0800,
    SRTINFO_SY_CONST   = 0x1000,
    SRTINFO_SZ_CONST   = 0x2000,

    RESULTFLAG_SCALE_ONE  = 0x1,
    RESULTFLAG_ROT_ZERO   = 0x2,
    RESULTFLAG_TRANS_ZERO = 0x4,

    SRTFLAG_SCALE_ONE = 0x4,

    RS_FUNC_JNT_SCALE = 0xE8
};

static inline void vecCross_(const VecFx32 *a, const VecFx32 *b, VecFx32 *axb) {
    fx32 x, y, z;

    x = (a->y * b->z - a->z * b->y) >> FX32_SHIFT;
    y = (a->z * b->x - a->x * b->z) >> FX32_SHIFT;
    z = (a->x * b->y - a->y * b->x) >> FX32_SHIFT;

    axb->x = x;
    axb->y = y;
    axb->z = z;
}

/*
 * Joint SRT result for joint dataIdx of a .nsbca animation at fx32 frame
 * Frame (already clamped by NNSi_G3dAnmCalcNsBca). The joint's tag word is
 * found via ofsTag[dataIdx]; the words after it are consumed in order:
 *  - identity tag: result flags scale-one | rot-zero | trans-zero, no data;
 *  - translation x/y/z: one constant word each, or a 2-word key-array
 *    descriptor read by getTransData_ (getTransDataEx_ when the frame has a
 *    fractional part and the animation's interpolation bit is set); or
 *    trans-zero flag / model rest translation (getMdlTrans_);
 *  - rotation: 2-word descriptor (getRotData_/getRotDataEx_), or one index
 *    word into the ofsRot3/ofsRot5 tables (getRotDataByIdx_), whose third
 *    row is rebuilt as row0 x row1; or rot-zero flag / getMdlRot_;
 *  - scale x/y/z: (scale, inverse scale) pairs, constant or keyed, gathered
 *    as 3 scales then 3 inverse scales; or scale-one flag / getMdlScale_
 *    (which returns without the hook below).
 * Finally the render state's joint scale hook gets the result, the scale
 * block, the current SBC command and the model SRT scale-one flag.
 */
void getJntSRTAnmResult_(ds_ptr pJntAnm_va, u32 dataIdx, s32 Frame, ds_ptr pResult_va) {
    NNSG3dResJntAnm *pJntAnm = (pJntAnm_va != 0u) ? DS_PTR(NNSG3dResJntAnm, pJntAnm_va) : NULL;
    NNSG3dJntAnmResult *pResult = (pResult_va != 0u) ? DS_PTR(NNSG3dJntAnmResult, pResult_va) : NULL;
    ds_ptr mark;
    ds_ptr scale_va;
    ds_ptr tmp_va;
    fx32 *scale; /* scale x, y, z, then inverse scale x, y, z */
    fx32 *tmp;
    u32 tag;
    BOOL interp;
    const u32 *pData;
    const u32 *pTag;

    mark    = ds_stack_mark();
    scale_va = ds_stack_alloc(sizeof(fx32) * 6u);
    tmp_va  = ds_stack_alloc(sizeof(fx32) * 2u);
    scale   = DS_PTR(fx32, scale_va);
    tmp     = DS_PTR(fx32, tmp_va);

    pTag = (const u32 *) ((const u8 *) pJntAnm + pJntAnm->ofsTag[dataIdx]);
    tag  = *pTag;

    if (tag & SRTINFO_IDENTITY) {
        pResult->flag = RESULTFLAG_SCALE_ONE | RESULTFLAG_ROT_ZERO | RESULTFLAG_TRANS_ZERO;
        goto POST_PROCESS;
    }

    pData = pTag + 1;

    interp = (Frame & FX32_DEC_MASK) && (pJntAnm->annFlag & ANM_OPTION_INTERPOLATION);

    pResult->flag = 0;

    if (!(tag & (SRTINFO_TRANS_ZERO | SRTINFO_TRANS_MDL))) {
        if (!(tag & SRTINFO_TX_CONST)) {
            if (interp) {
                getTransDataEx_(ds_host_to_va(&pResult->trans.x), Frame, ds_host_to_va(pData), pJntAnm_va);
            } else {
                getTransData_(ds_host_to_va(&pResult->trans.x), Frame, ds_host_to_va(pData), pJntAnm_va);
            }
            pData += 2;
        } else {
            pResult->trans.x = *(const fx32 *) pData++;
        }

        if (!(tag & SRTINFO_TY_CONST)) {
            if (interp) {
                getTransDataEx_(ds_host_to_va(&pResult->trans.y), Frame, ds_host_to_va(pData), pJntAnm_va);
            } else {
                getTransData_(ds_host_to_va(&pResult->trans.y), Frame, ds_host_to_va(pData), pJntAnm_va);
            }
            pData += 2;
        } else {
            pResult->trans.y = *(const fx32 *) pData++;
        }

        if (!(tag & SRTINFO_TZ_CONST)) {
            if (interp) {
                getTransDataEx_(ds_host_to_va(&pResult->trans.z), Frame, ds_host_to_va(pData), pJntAnm_va);
            } else {
                getTransData_(ds_host_to_va(&pResult->trans.z), Frame, ds_host_to_va(pData), pJntAnm_va);
            }
            pData += 2;
        } else {
            pResult->trans.z = *(const fx32 *) pData++;
        }
    } else {
        if (tag & SRTINFO_TRANS_ZERO) {
            pResult->flag |= RESULTFLAG_TRANS_ZERO;
        } else {
            getMdlTrans_(pResult_va);
        }
    }

    if (!(tag & (SRTINFO_ROT_ZERO | SRTINFO_ROT_MDL))) {
        if (!(tag & SRTINFO_ROT_CONST)) {
            if (interp) {
                getRotDataEx_(ds_host_to_va(&pResult->rot), Frame, ds_host_to_va(pData), pJntAnm_va);
            } else {
                getRotData_(ds_host_to_va(&pResult->rot), Frame, ds_host_to_va(pData), pJntAnm_va);
            }
            pData += 2;
        } else {
            ds_ptr rot3_va = (ds_ptr)((u32)pJntAnm_va + (u32)pJntAnm->ofsRot3);
            ds_ptr rot5_va = (ds_ptr)((u32)pJntAnm_va + (u32)pJntAnm->ofsRot5);
            if (getRotDataByIdx_(ds_host_to_va(&pResult->rot), rot3_va, rot5_va, (u16)*pData)) {
                vecCross_((const VecFx32 *) &pResult->rot._00, (const VecFx32 *) &pResult->rot._10,
                          (VecFx32 *) &pResult->rot._20);
            }
            pData += 1;
        }
    } else {
        if (tag & SRTINFO_ROT_ZERO) {
            pResult->flag |= RESULTFLAG_ROT_ZERO;
        } else {
            getMdlRot_(pResult_va);
        }
    }

    if (!(tag & (SRTINFO_SCALE_ONE | SRTINFO_SCALE_MDL))) {
        if (!(tag & SRTINFO_SX_CONST)) {
            if (interp) {
                getScaleDataEx_(tmp_va, Frame, ds_host_to_va(pData), pJntAnm_va);
            } else {
                getScaleData_(tmp_va, Frame, ds_host_to_va(pData), pJntAnm_va);
            }
            scale[0] = tmp[0];
            scale[3] = tmp[1];
        } else {
            scale[0] = pData[0];
            scale[3] = pData[1];
        }

        if (!(tag & SRTINFO_SY_CONST)) {
            if (interp) {
                getScaleDataEx_(tmp_va, Frame, ds_host_to_va(pData + 2), pJntAnm_va);
            } else {
                getScaleData_(tmp_va, Frame, ds_host_to_va(pData + 2), pJntAnm_va);
            }
            scale[1] = tmp[0];
            scale[4] = tmp[1];
        } else {
            scale[1] = pData[2];
            scale[4] = pData[3];
        }

        if (!(tag & SRTINFO_SZ_CONST)) {
            if (interp) {
                getScaleDataEx_(tmp_va, Frame, ds_host_to_va(pData + 4), pJntAnm_va);
            } else {
                getScaleData_(tmp_va, Frame, ds_host_to_va(pData + 4), pJntAnm_va);
            }
            scale[2] = tmp[0];
            scale[5] = tmp[1];
        } else {
            scale[2] = pData[4];
            scale[5] = pData[5];
        }
    } else {
        if (tag & SRTINFO_SCALE_ONE) {
            pResult->flag |= RESULTFLAG_SCALE_ONE;
        } else {
            getMdlScale_(pResult_va);
            ds_stack_restore(mark);
            return;
        }
    }

POST_PROCESS:
    {
        ds_ptr rs_va = DS_GLOBAL(ds_ptr, NNS_G3dRS);
        ds_ptr hook_va = DS_FIELD_R(ds_ptr, rs_va, RS_FUNC_JNT_SCALE);
        ds_ptr cmd_va = DS_FIELD_R(ds_ptr, rs_va, 0);
        u32 srtflag = (pResult->flag & RESULTFLAG_SCALE_ONE) ? SRTFLAG_SCALE_ONE : 0u;
        DS_ICALL(hook_va, void (*)(ds_ptr, ds_ptr, ds_ptr, u32),
                 pResult_va, scale_va, cmd_va, srtflag);
    }
    ds_stack_restore(mark);
}
