/* Converted from lsw2-cpp (func_0200fb9c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0200fb9c(ds_ptr arg0_va) {
    ds_ptr ctx;
    s32 mode;
    ds_ptr node;
    ds_ptr obj;
    s32 skip;
    u32 flags;
    u16 state;

    ctx = DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 0x0u);
    mode = (ctx != 0u) ? DS_FIELD_R(s32, ctx, 0x4u) : 0;
    if (mode != 4) {
        return;
    }
    node = DS_FIELD_R(ds_ptr, arg0_va, 0x4u);
    if (node == 0u) {
        return;
    }
    do {
        obj   = DS_FIELD_R(ds_ptr, node, 0x0u);
        flags = DS_FIELD_R(u32, obj, 0x8u);
        if ((flags & 0x304001u) == 0x104001u) {
            skip  = 1;
            state = DS_FIELD_R(u16, obj, 0x1a8u);
            if ((state & 0x8u) == 0u) {
                if (func_0200aef8(obj + 0xb0u, func_020aaea8() + 0x28u, 0x64000) != 0) {
                    skip = 0;
                }
            }
            if (skip == 0) {
                func_0200fc60(obj + 0xb0u, 0x1000);
            }
        }
        node = DS_FIELD_R(ds_ptr, node, 0x4u);
    } while (node != 0u);
}
