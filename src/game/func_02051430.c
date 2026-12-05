/* Converted from lsw2-cpp (func_02051430) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02051430(ds_ptr arg0_va) {
    ds_ptr mark = ds_stack_mark();

    /* Fixed-point 12.12 position vector: x@+0, y@+4, z@+8 (word stores). */
    ds_ptr pos_va = ds_stack_alloc(12);
    s32 x = ((s32)DS_FIELD_R(s16, arg0_va, 0x0)) << 12;
    s32 y = ((s32)DS_FIELD_R(s16, arg0_va, 0x2)) << 12;
    s32 z = ((s32)DS_FIELD_R(s16, arg0_va, 0x4)) << 12;
    DS_FIELD_W(s32, pos_va, 0x0, x);
    DS_FIELD_W(s32, pos_va, 0x4, y);
    DS_FIELD_W(s32, pos_va, 0x8, z);

    ds_ptr obj = func_0205e80c(0xd4u, 0u, 4);
    if (obj != 0) {
        /* Rotation: u16 x@+0, y@+2, z@+4 -- all zero (halfword stores). 8 bytes
           keeps the following allocations word-aligned like the ARM frame. */
        ds_ptr rot_va = ds_stack_alloc(8);
        DS_FIELD_W(u16, rot_va, 0x0, 0u);
        DS_FIELD_W(u16, rot_va, 0x2, 0u);
        DS_FIELD_W(u16, rot_va, 0x4, 0u);

        /* Scale: s32 x@+0, y@+4, z@+8 -- all 0x1000 (word stores). */
        ds_ptr scale_va = ds_stack_alloc(12);
        DS_FIELD_W(s32, scale_va, 0x0, 0x1000);
        DS_FIELD_W(s32, scale_va, 0x4, 0x1000);
        DS_FIELD_W(s32, scale_va, 0x8, 0x1000);

        /* Matrix scratch (0x48 bytes), filled by func_020accac. */
        ds_ptr m_va = ds_stack_alloc(0x48u);

        func_020accac(m_va, pos_va, rot_va, scale_va);
        obj = func_020179b4(obj, 0x200, 0, (s32)m_va);
    }

    DS_FIELD_W(u32, obj, 0x8, DS_FIELD_R(u32, obj, 0x8) | 0x200000u);
    ds_stack_restore(mark);
    return obj;
}
