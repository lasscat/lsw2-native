/* Converted from lsw2-cpp (NNSi_G3dFuncSbc_POSSCALE) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    RS_FLAG_NO_GE_CMD_A = 0x100,
    RS_FLAG_NO_GE_CMD_B = 0x200,
    G3OP_SCALE          = 0x1B,
    G3OP_SCALE_NPARAMS  = 3
};

/*
 * SBC (model render bytecode) handler for the POSSCALE opcode. Unless the
 * render state suppresses geometry commands, multiplies the current matrix by a
 * uniform scale: the state's position scale at 0xE0 when opt == 0, else its
 * inverse position scale at 0xE4. Always advances the bytecode pointer at +0.
 */
void NNSi_G3dFuncSbc_POSSCALE(ds_ptr rs_va, u32 opt) {
    ds_ptr mark;
    ds_ptr vec_va;
    u32 flag;
    s32 scale;

    flag = DS_FIELD_R(u32, rs_va, 8);
    if (!(flag & RS_FLAG_NO_GE_CMD_A) && !(flag & RS_FLAG_NO_GE_CMD_B)) {
        mark   = ds_stack_mark();
        vec_va = ds_stack_alloc(sizeof(s32) * G3OP_SCALE_NPARAMS);

        scale = opt == 0 ? DS_FIELD_R(s32, rs_va, 0xE0) : DS_FIELD_R(s32, rs_va, 0xE4);
        DS_FIELD_W(s32, vec_va, 0, scale);
        DS_FIELD_W(s32, vec_va, 4, scale);
        DS_FIELD_W(s32, vec_va, 8, scale);
        NNS_G3dGeBufferOP_N(G3OP_SCALE, vec_va, G3OP_SCALE_NPARAMS);
        ds_stack_restore(mark);
    }
    DS_FIELD_W(ds_ptr, rs_va, 0, DS_FIELD_R(ds_ptr, rs_va, 0) + 1);
}
