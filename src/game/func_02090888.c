/* Converted from lsw2-cpp (func_02090888) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02090888(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    u64 v;
    u32 w;
    ds_ptr p;
    ds_ptr tbl;
    ds_ptr e;

    v   = (u64) (u32) a2 * 0x1ff6210ULL;
    w   = (u32) (v >> 6);
    p   = (ds_ptr) a0 + 0x28u;
    tbl = p + 0x400u;
    e   = tbl + (u32) a1 * 16u;

    DS_FIELD_W(u32, e, 0x4, (u32) a2);
    DS_FIELD_W(u32, e, 0x8, w);
    DS_FIELD_W(u32, e, 0x0, 0u);
    DS_FIELD_W(u8, e, 0xF, (u8) a3);
    DS_FIELD_W(u8, e, 0xE, (u8) a4);
    DS_FIELD_W(u8, e, 0xC, 1u);
    DS_FIELD_W(u8, e, 0xD, 0u);
}
