/* Converted from lsw2-cpp (NNSi_G3dFuncSbc_SHP_InternalDefault) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void (*SbcCallbackFn)(ds_ptr rs_va);

enum {
    RS_OFS_FLAG      = 0x08,
    RS_OFS_CB_SHP    = 0x20, /* cbVecFunc[5] */
    RS_OFS_TIMING    = 0x91, /* cbTiming[5] */
    RSFLAG_SKIP      = 0x40,
    RSFLAG_OPT_NOSHP = 0x100,
    SHP_OFS_DL_OFS   = 0x08,
    SHP_OFS_DL_SIZE  = 0x0c,
};

void NNSi_G3dFuncSbc_SHP_InternalDefault(ds_ptr rs_va, u32 opt, ds_ptr shp_va, u32 idx_shp) {
    DS_UNUSED(opt);
    DS_UNUSED(idx_shp);

    u32 skip;
    u8  timing;

    if (DS_FIELD_R(ds_ptr, rs_va, RS_OFS_CB_SHP) != 0u) {
        timing = DS_FIELD_R(u8, rs_va, RS_OFS_TIMING);
    } else {
        timing = 0u;
    }

    if (timing == 1u) {
        DS_FIELD_W(u32, rs_va, RS_OFS_FLAG, DS_FIELD_R(u32, rs_va, RS_OFS_FLAG) & ~(u32)RSFLAG_SKIP);
        DS_ICALL(DS_FIELD_R(ds_ptr, rs_va, RS_OFS_CB_SHP), SbcCallbackFn, rs_va);
        if (DS_FIELD_R(ds_ptr, rs_va, RS_OFS_CB_SHP) != 0u) {
            timing = DS_FIELD_R(u8, rs_va, RS_OFS_TIMING);
        } else {
            timing = 0u;
        }
        skip = DS_FIELD_R(u32, rs_va, RS_OFS_FLAG) & (u32)RSFLAG_SKIP;
    } else {
        skip = 0u;
    }

    if ((skip == 0u) && ((DS_FIELD_R(u32, rs_va, RS_OFS_FLAG) & (u32)RSFLAG_OPT_NOSHP) == 0u)) {
        ds_ptr dl_va   = shp_va + DS_FIELD_R(u32, shp_va, SHP_OFS_DL_OFS);
        u32    dl_size = DS_FIELD_R(u32, shp_va, SHP_OFS_DL_SIZE);
        NNS_G3dGeSendDL(dl_va, dl_size);
    }

    if (timing == 2u) {
        DS_FIELD_W(u32, rs_va, RS_OFS_FLAG, DS_FIELD_R(u32, rs_va, RS_OFS_FLAG) & ~(u32)RSFLAG_SKIP);
        DS_ICALL(DS_FIELD_R(ds_ptr, rs_va, RS_OFS_CB_SHP), SbcCallbackFn, rs_va);
        if (DS_FIELD_R(ds_ptr, rs_va, RS_OFS_CB_SHP) != 0u) {
            timing = DS_FIELD_R(u8, rs_va, RS_OFS_TIMING);
        } else {
            timing = 0u;
        }
    }

    if (timing != 3u) {
        return;
    }
    DS_FIELD_W(u32, rs_va, RS_OFS_FLAG, DS_FIELD_R(u32, rs_va, RS_OFS_FLAG) & ~(u32)RSFLAG_SKIP);
    DS_ICALL(DS_FIELD_R(ds_ptr, rs_va, RS_OFS_CB_SHP), SbcCallbackFn, rs_va);
}
