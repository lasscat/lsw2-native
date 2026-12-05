/* Converted from lsw2-cpp (NNSi_G3dFuncSbc_MTX) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* ARM field offsets: c +0x00, unk4 +0x04, flag +0x08,
 * cbVecFunc[32] +0x0c (cmd 3 -> +0x18), cbVecTiming[32] +0x8c (cmd 3 -> +0x8f). */
typedef struct {
    ds_ptr c;
    u32 unk4;
    u32 flag;
    ds_ptr cbVecFunc[32];
    u8 cbVecTiming[32];
} NNSG3dRS;

typedef void (*NNSG3dSbcCallBackFn)(ds_ptr);

enum {
    RSFLAG_NODE_VISIBLE     = 0x001,
    RSFLAG_SKIP             = 0x040,
    RSFLAG_OPT_NOGECMD      = 0x100,
    RSFLAG_OPT_SKIP_SBCDRAW = 0x200,
    SBC_MTX                 = 3,
    CALLBACK_TIMING_NONE    = 0,
    CALLBACK_TIMING_A       = 1,
    CALLBACK_TIMING_C       = 3,
    G3OP_RESTORE_MTX        = 0x14,
};

/* The ARM loads the callback word from rs+0x0c+cmd*4 and blx r1; this is a
 * direct function-pointer field, not a vtable, so DS_ICALL is used. */
static inline u32 CheckFuncCallBack(ds_ptr rs_va, u32 cmd) {
    ds_ptr fn = DS_FIELD_R(ds_ptr, rs_va, 0x0cu + cmd * 4u);
    return fn != 0u ? (u32) DS_FIELD_R(u8, rs_va, 0x8cu + cmd) : (u32) CALLBACK_TIMING_NONE;
}

static inline u32 CallBackCheck_A(ds_ptr rs_va, u32 cmd, u32 *pTiming) {
    u32 timing = CheckFuncCallBack(rs_va, cmd);
    *pTiming   = timing;
    if (timing == CALLBACK_TIMING_A) {
        DS_FIELD_W(u32, rs_va, 8u, DS_FIELD_R(u32, rs_va, 8u) & ~(u32) RSFLAG_SKIP);
        DS_ICALL(DS_FIELD_R(ds_ptr, rs_va, 0x0cu + cmd * 4u), NNSG3dSbcCallBackFn, rs_va);
        *pTiming = CheckFuncCallBack(rs_va, cmd);
        return DS_FIELD_R(u32, rs_va, 8u) & (u32) RSFLAG_SKIP;
    }
    return 0u;
}

static inline void CallBackCheck_C(ds_ptr rs_va, u32 cmd, u32 timing) {
    if (timing == CALLBACK_TIMING_C) {
        DS_FIELD_W(u32, rs_va, 8u, DS_FIELD_R(u32, rs_va, 8u) & ~(u32) RSFLAG_SKIP);
        DS_ICALL(DS_FIELD_R(ds_ptr, rs_va, 0x0cu + cmd * 4u), NNSG3dSbcCallBackFn, rs_va);
    }
}

/*
 * SBC MTX command handler. Unless drawing is skipped or the node is invisible,
 * run a timing-A callback (which may set the skip flag), then, if neither
 * skipped nor GE commands are disabled, queue a geometry MTX_RESTORE (0x14) of
 * the stack index; finally run a timing-C callback. Always advances c past the
 * two-byte command. `opt` is unused.
 */
void NNSi_G3dFuncSbc_MTX(ds_ptr rs_va, u32 opt) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr arg_va = ds_stack_alloc(4u);
    u32 flag = DS_FIELD_R(u32, rs_va, 8u);

    DS_UNUSED(opt);
    if (!(flag & RSFLAG_OPT_SKIP_SBCDRAW) && (flag & RSFLAG_NODE_VISIBLE)) {
        u32 timing;
        if (!CallBackCheck_A(rs_va, SBC_MTX, &timing)) {
            u32 arg = (u32) DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, rs_va, 0u), 1u);
            DS_FIELD_W(u32, arg_va, 0u, arg);
            if (!(DS_FIELD_R(u32, rs_va, 8u) & RSFLAG_OPT_NOGECMD)) {
                NNS_G3dGeBufferOP_N(G3OP_RESTORE_MTX, arg_va, 1u);
            }
        }
        CallBackCheck_C(rs_va, SBC_MTX, timing);
    }
    DS_FIELD_W(ds_ptr, rs_va, 0u, DS_FIELD_R(ds_ptr, rs_va, 0u) + 2u);
    ds_stack_restore(mark);
}
