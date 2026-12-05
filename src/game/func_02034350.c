/* Converted from lsw2-cpp (func_02034350) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct List {
    ds_ptr pad;
    ds_ptr head;
} List;

enum {
    INFO_RELEASE_MASK = 0x802u,
    PROBE_RADIUS      = 0x32000,
    KIND_TARGET       = 0x5Eu,
    ANIM_KIND_MATCH   = 3u,
    NO_RESULT         = 5
};

/* Per-frame update: releases linked state, probes nearby objects for a match, then dispatches on the mode byte. */
void func_02034350(ds_ptr arg0_va) {
    ds_ptr info_va;
    ds_ptr link_va;
    ds_ptr p50_va;
    s32 found;
    ds_ptr node_va;
    ds_ptr other_va;
    ds_ptr anim_va;
    s32 res;

    info_va = DS_FIELD_R(ds_ptr, arg0_va, 4u);
    if ((DS_FIELD_R(u32, info_va, 8u) & INFO_RELEASE_MASK) != 0u) {
        link_va = DS_FIELD_R(ds_ptr, arg0_va, 0x4cu);
        if (link_va != 0u) {
            DS_FIELD_R(u32, link_va, 8u) |= 2u;
            DS_FIELD_W(ds_ptr, arg0_va, 0x4cu, 0u);
        }
        p50_va = DS_FIELD_R(ds_ptr, arg0_va, 0x50u);
        if (p50_va != 0u) {
            func_020b973c(p50_va);
            DS_FIELD_W(ds_ptr, arg0_va, 0x50u, 0u);
        }
    }
    func_0202fa64(arg0_va);
    if ((DS_FIELD_R(u8, arg0_va, 0x0cu) & 2u) == 0u) {
        return;
    }
    if (DS_FIELD_R(u8, arg0_va, 0x34u) != 0u && DS_FIELD_R(u8, arg0_va, 0x30u) != 4u) {
        found = 0;
        for (node_va = DS_GLOBAL(List, data_027e0308).head; node_va != 0u && found == 0;
             node_va = DS_FIELD_R(ds_ptr, node_va, 4u)) {
            other_va = DS_FIELD_R(ds_ptr, node_va, 0u);
            if (DS_FIELD_R(u8, other_va, 0x6bbu) != KIND_TARGET) {
                continue;
            }
            if (func_0200aef8(DS_FIELD_R(ds_ptr, arg0_va, 4u) + 0xb0u, other_va + 0xb0u, PROBE_RADIUS) != 0) {
                anim_va = DS_FIELD_R(ds_ptr, other_va, 0x5f8u);
                if (anim_va != 0u && DS_FIELD_R(u8, anim_va, 0x0eu) == ANIM_KIND_MATCH) {
                    res = func_020363b0(anim_va, (s32)DS_FIELD_R(ds_ptr, arg0_va, 4u));
                    if (res != NO_RESULT) {
                        func_020351c0(arg0_va, (s32)other_va, (s8)res);
                        found = 1;
                    }
                }
            }
        }
    }
    switch (DS_FIELD_R(u8, arg0_va, 0x30u)) {
        case 1:
            func_02034c68(arg0_va);
            break;
        case 2:
            func_02034e24(arg0_va);
            break;
        case 3:
            func_02035030(arg0_va);
            break;
        case 4:
            func_02035274(arg0_va);
            break;
        case 5:
            func_020357c8(arg0_va);
            break;
        case 6:
            func_02035cd0(arg0_va);
            break;
    }
}
