/* Converted from lsw2-cpp (func_01ffb680) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void (*SbcCallbackFn)(ds_ptr rs_va);

enum {
    RS_OFS_FLAG   = 0x08,
    RS_OFS_CB_RET = 0x10, /* cbVecFunc[1] */
    RSFLAG_END    = 0x20,
};

/*
 * SBC slot 1 handler (RET, 0x01ffb680): invokes optional rs->cbVecFunc[1](rs),
 * then sets RSFLAG_END (0x20) in rs->flag.
 */
void func_01ffb680(ds_ptr rs_va, u32 opt) {
    DS_UNUSED(opt);
    ds_ptr cb_va = DS_FIELD_R(ds_ptr, rs_va, RS_OFS_CB_RET);
    if (cb_va != 0u) {
        DS_ICALL(cb_va, SbcCallbackFn, rs_va);
    }
    DS_FIELD_W(u32, rs_va, RS_OFS_FLAG, DS_FIELD_R(u32, rs_va, RS_OFS_FLAG) | (u32)RSFLAG_END);
}
