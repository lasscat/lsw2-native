/* Converted from lsw2-cpp (func_01ffb658) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void (*SbcCallbackFn)(ds_ptr rs_va);

enum {
    RS_OFS_CURSOR = 0x00,
    RS_OFS_CB_NOP = 0x0c, /* cbVecFunc[0] */
};

/*
 * SBC slot 0 handler (NOP, 0x01ffb658): invokes optional rs->cbVecFunc[0](rs),
 * then advances rs->c by 1 byte.
 */
void func_01ffb658(ds_ptr rs_va, u32 opt) {
    DS_UNUSED(opt);
    ds_ptr cb_va = DS_FIELD_R(ds_ptr, rs_va, RS_OFS_CB_NOP);
    if (cb_va != 0u) {
        DS_ICALL(cb_va, SbcCallbackFn, rs_va);
    }
    DS_FIELD_W(ds_ptr, rs_va, RS_OFS_CURSOR, DS_FIELD_R(ds_ptr, rs_va, RS_OFS_CURSOR) + 1u);
}
