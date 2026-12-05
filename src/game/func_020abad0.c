/* Converted from lsw2-cpp (func_020abad0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    RES_BLOCK_OFF       = 0x2,
    RES_ENTRY_TABLE_OFF = 0xa,
    ENTRY_DATA_OFF      = 0x1c,
    SRC_TABLE_OFF       = 0x34,
    SRC_VALUE_OFF       = 0x2c,
    HALF_FLAG           = 0x1
};

/* For each record of the block in arg1, combine the record's first value with
 * the value in arg2 (both halved unless HALF_FLAG is set) and store the 16-bit
 * sum into every entry the record references. Always returns 1. */
s32 func_020abad0(s32 arg0, ds_ptr arg1, ds_ptr arg2) {
    ds_ptr hdr;
    ds_ptr baseB;
    u16 add;
    ds_ptr tabB;
    s32 i;
    u16 first;
    ds_ptr recB;
    ds_ptr recA;
    ds_ptr tabA;
    s32 j;
    ds_ptr ids;
    ds_ptr q;

    (void) arg0;
    hdr = arg1 + DS_FIELD_R(u16, arg1, RES_BLOCK_OFF);
    for (i = 0; i < (s32) DS_FIELD_R(u8, hdr, 1); i++) {
        tabB  = arg2 + DS_FIELD_R(u16, arg2, SRC_TABLE_OFF);
        tabB  = tabB + DS_FIELD_R(u16, tabB, 6);
        baseB = tabB + 4;
        recB  = baseB + (u32) DS_FIELD_R(u16, tabB, 0) * (u32) i;
        first = DS_FIELD_R(u16, recB, 0);
        tabA  = hdr + DS_FIELD_R(u16, hdr, 6);
        recA  = tabA + 4 + (u32) DS_FIELD_R(u16, tabA, 0) * (u32) i;
        ids   = arg1 + DS_FIELD_R(u16, recA, 0);
        add   = DS_FIELD_R(u32, arg2, SRC_VALUE_OFF);
        if (!(DS_FIELD_R(u16, recB, 2) & HALF_FLAG)) {
            first = first >> 1;
            add   = add >> 1;
        }
        q = arg1 + 4 + DS_FIELD_R(u16, arg1, RES_ENTRY_TABLE_OFF);
        for (j = 0; j < (s32) DS_FIELD_R(u8, recA, 2); j++) {
            ds_ptr p = q + (u32) DS_FIELD_R(u16, q, 0) * DS_FIELD_R(u8, ids, (u32) j);
            DS_FIELD_W(u16, arg1 + DS_FIELD_R(u32, p, 4), ENTRY_DATA_OFF,
                       (u16) (first + add));
        }
    }
    return 1;
}
