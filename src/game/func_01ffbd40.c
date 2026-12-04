/* Converted from lsw2-cpp (func_01ffbd40) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void (*MatInternalFn)(ds_ptr rs_va, u32 opt, ds_ptr rec_va, u32 idx);

enum {
    RS_OFS_CURSOR    = 0x00,
    RS_OFS_FLAG      = 0x08,
    RS_OFS_CUR_MAT   = 0xad,
    RS_OFS_RES_MAT   = 0xd8,
    FLAG_FORCE       = 0x01,
    FLAG_CACHED      = 0x08,
    FLAG_NO_DISPATCH = 0x200,
    INDEX_OFFSET     = 0x04,
    INDEX_TABLE_OFS  = 0x0a,
    ENTRY_RECORD_OFS = 0x04,
    COMMAND_SIZE     = 2,
};

/*
 * SBC slot 4 handler (MAT, 0x01ffbd40): resolves the material record for
 * rs->c[1] and dispatches via data_021013b8[tag](rs_va, opt, rec_va, idx),
 * then advances rs->c by 2 bytes.
 */
void func_01ffbd40(ds_ptr rs_va, u32 opt) {
    u32 flags = DS_FIELD_R(u32, rs_va, RS_OFS_FLAG);

    if ((flags & (u32)FLAG_NO_DISPATCH) == 0u) {
        ds_ptr cursor_va = DS_FIELD_R(ds_ptr, rs_va, RS_OFS_CURSOR);
        u32    idx       = (u32)(*DS_PTR(u8, cursor_va + 1u));

        if (((flags & (u32)FLAG_FORCE) != 0u) ||
            ((flags & (u32)FLAG_CACHED) == 0u) ||
            (idx != (u32)DS_FIELD_R(u8, rs_va, RS_OFS_CUR_MAT))) {
            ds_ptr data_va = DS_FIELD_R(ds_ptr, rs_va, RS_OFS_RES_MAT);
            u16    tbl_ofs = DS_FIELD_R(u16, data_va, INDEX_TABLE_OFS);
            ds_ptr tbl_va  = data_va + (u32)INDEX_OFFSET + (u32)tbl_ofs;
            u16    stride  = *DS_PTR(u16, tbl_va);
            u32    rec_ofs = DS_FIELD_R(u32, tbl_va + (u32)stride * idx, ENTRY_RECORD_OFS);
            ds_ptr rec_va  = data_va + rec_ofs;
            u16    tag     = *DS_PTR(u16, rec_va);
            ds_ptr fn_va   = DS_PTR(ds_ptr, DS_ADDR(data_021013b8))[tag];

            DS_ICALL(fn_va, MatInternalFn, rs_va, opt, rec_va, idx);
        }
    }

    DS_FIELD_W(ds_ptr, rs_va, RS_OFS_CURSOR, DS_FIELD_R(ds_ptr, rs_va, RS_OFS_CURSOR) + (u32)COMMAND_SIZE);
}
