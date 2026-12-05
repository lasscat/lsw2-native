/* Converted from lsw2-cpp (NNSi_G3dSendJointSRTBasic) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* NNSG3dJntAnmResult layout: flag @0x00, scale @0x04, scaleEx0 @0x10,
 * scaleEx1 @0x1c, rot @0x28 (9 words), trans @0x4c (3 words).
 * All addresses passed to NNS_G3dGeBufferOP_N are 32-bit DS addresses. */

enum {
    JNTANM_RESULTFLAG_SCALE_ONE  = 0x01,
    JNTANM_RESULTFLAG_ROT_ZERO   = 0x02,
    JNTANM_RESULTFLAG_TRANS_ZERO = 0x04,
};

enum {
    G3OP_MTX_MULT_4x3 = 0x19,
    G3OP_MTX_MULT_3x3 = 0x1a,
    G3OP_MTX_SCALE    = 0x1b,
    G3OP_MTX_TRANS    = 0x1c,
};

/* Parameter word counts of the geometry commands above. */
enum {
    G3OP_MTX_MULT_4x3_NPARAMS = 12,
    G3OP_MTX_MULT_3x3_NPARAMS = 9,
    G3OP_MTX_SCALE_NPARAMS    = 3,
    G3OP_MTX_TRANS_NPARAMS    = 3,
};

/*
 * Basic SRT handler (entry of G3d_gSRTTransformHandlers): pushes one joint's
 * animation result onto the current matrix via the geometry command buffer.
 * Rotation and translation are sent as one 4x3 multiply, or alone as a 3x3
 * multiply / a translate when the other is flagged zero; scale is sent last
 * unless flagged as one.
 */
void NNSi_G3dSendJointSRTBasic(ds_ptr result_va) {
    u32 flag = DS_FIELD_R(u32, result_va, 0x00);

    if (!(flag & JNTANM_RESULTFLAG_TRANS_ZERO)) {
        if (!(flag & JNTANM_RESULTFLAG_ROT_ZERO)) {
            /* rotation + translation are contiguous: 12 words @result+0x28 */
            NNS_G3dGeBufferOP_N(G3OP_MTX_MULT_4x3, result_va + 0x28u,
                                G3OP_MTX_MULT_4x3_NPARAMS);
        } else {
            NNS_G3dGeBufferOP_N(G3OP_MTX_TRANS, result_va + 0x4cu,
                                G3OP_MTX_TRANS_NPARAMS);
        }
    } else {
        if (!(flag & JNTANM_RESULTFLAG_ROT_ZERO)) {
            NNS_G3dGeBufferOP_N(G3OP_MTX_MULT_3x3, result_va + 0x28u,
                                G3OP_MTX_MULT_3x3_NPARAMS);
        }
    }
    if (!(DS_FIELD_R(u32, result_va, 0x00) & JNTANM_RESULTFLAG_SCALE_ONE)) {
        NNS_G3dGeBufferOP_N(G3OP_MTX_SCALE, result_va + 0x04u,
                            G3OP_MTX_SCALE_NPARAMS);
    }
}
