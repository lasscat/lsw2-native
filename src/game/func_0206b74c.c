/* Converted from lsw2-cpp (func_0206b74c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0206b74c(ds_ptr arg0_va) {
    ds_ptr s_va;
    u32 i;

    s_va = arg0_va;
    do {
        DS_FIELD_W(s32, s_va, 0x4u, 0);
        DS_FIELD_W(s32, s_va, 0x8u, 0);
        func_020534e0(s_va + 0xCu);
        s_va += 0x20u;
    } while (s_va < arg0_va + 0x40u);
    DS_FIELD_W(s32, arg0_va, 0x40u, 0);
    DS_FIELD_W(s32, arg0_va, 0x44u, 0);
    DS_FIELD_W(s32, arg0_va, 0x48u, 0);
    func_02067bc0(arg0_va + 0x4Cu);
    func_020534e0(arg0_va + 0x54u);
    DS_FIELD_W(s32, arg0_va, 0x5Cu, 2);
    DS_FIELD_W(s32, arg0_va, 0x60u, -1);
    DS_FIELD_W(s32, arg0_va, 0x70u, 0xA0);
    DS_FIELD_W(u16, arg0_va, 0x884u, 6u);
    DS_FIELD_W(u16, arg0_va, 0x888u, 0u);
    DS_FIELD_W(u16, arg0_va, 0x88Au, 0u);
    DS_FIELD_W(u16, arg0_va, 0x880u, 1u);
    for (i = 0u; i < 2u; i++) {
        ds_ptr slot_va = arg0_va + i * 0x20u;
        DS_FIELD_W(s32, slot_va, 0x0u, 0);
        DS_FIELD_W(u16, slot_va, 0x14u, 0u);
        DS_FIELD_W(u16, slot_va, 0x16u, 0u);
        DS_FIELD_W(u16, slot_va, 0x18u, 0u);
        DS_FIELD_W(u16, slot_va, 0x1Cu, 0u);
        DS_FIELD_W(u16, slot_va, 0x1Au, DS_FIELD_R(u16, slot_va, 0x1Cu));
    }
    return arg0_va;
}
