/* Converted from lsw2-cpp (G3d_RenderSBCCommands) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void (*SbcFunc)(ds_ptr rs_va, u32 opt);

enum {
    RS_OFS_CURSOR = 0x00,
    RS_OFS_FLAG   = 0x08,
    RSFLAG_END    = 0x20, /* set by slot-1 handler func_01ffb680 (RET) */
    RSFLAG_SKIP   = 0x40,
    SBC_OP_MASK   = 0x1f,
    SBC_OPT_MASK  = 0xe0,
};

/*
 * SBC (structure byte code) interpreter loop (0x01ffb350): clears the skip
 * flag, reads the current command byte through rs->c, and dispatches its low
 * 5 bits through the SBC handler table (data_02101498), passing (rs_va, cmd & 0xe0).
 * Repeats until a handler sets the end flag (0x20).
 */
void G3d_RenderSBCCommands(ds_ptr rs_va) {
    do {
        u32 flag = DS_FIELD_R(u32, rs_va, RS_OFS_FLAG);
        flag &= ~(u32)RSFLAG_SKIP;
        DS_FIELD_W(u32, rs_va, RS_OFS_FLAG, flag);

        ds_ptr cursor_va  = DS_FIELD_R(ds_ptr, rs_va, RS_OFS_CURSOR);
        u8     cmd        = *DS_PTR(u8, cursor_va);
        ds_ptr handler_va = DS_PTR(ds_ptr, DS_ADDR(data_02101498))[cmd & SBC_OP_MASK];
        DS_ICALL(handler_va, SbcFunc, rs_va, (u32)(cmd & SBC_OPT_MASK));
    } while ((DS_FIELD_R(u32, rs_va, RS_OFS_FLAG) & (u32)RSFLAG_END) == 0u);
}
