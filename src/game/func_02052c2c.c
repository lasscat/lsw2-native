/* Converted from lsw2-cpp (func_02052c2c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Fixed-point 12.12 vector. The four locals below are built in the DS scratch
 * stack because their addresses are passed as ds_ptr to the ROM functions. */
typedef struct V3 {
    s32 x, y, z;
} V3;

typedef struct S16V3 {
    s16 x, y, z;
} S16V3;

typedef struct R3 {
    u16 x, y, z;
} R3;

typedef struct Mtx {
    u8 d[0x48];
} Mtx;

/* Plain-name ROM functions; the C++ new/constructor sequence is spelled out as the calls it compiles to. */
ds_ptr func_02052c2c(ds_ptr arg0_va) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr rot_va = ds_stack_alloc(0x08u);
    ds_ptr scale_va = ds_stack_alloc(0x0cu);
    ds_ptr pos_va = ds_stack_alloc(0x0cu);
    ds_ptr m_va = ds_stack_alloc(0x48u);
    s16 ax, ay, az;
    ds_ptr obj;

    ax = DS_FIELD_R(s16, arg0_va, 0x00u);
    ay = DS_FIELD_R(s16, arg0_va, 0x02u);
    az = DS_FIELD_R(s16, arg0_va, 0x04u);
    /* ldrsh then lsl #12: keep the sign extension of each halfword. */
    DS_FIELD_W(s32, pos_va, 0x00u, (s32) ax << 12);
    DS_FIELD_W(s32, pos_va, 0x04u, (s32) ay << 12);
    DS_FIELD_W(s32, pos_va, 0x08u, (s32) az << 12);

    obj = func_0205e80c(0xd4u, 0u, 4);
    if (obj != 0u) {
        /* Six explicit stores, exactly as ARM: str lr/ip at sp+8/+0xc/+0x10
         * and strh ip at sp+0/+2/+4. No loop/branch was introduced. */
        DS_FIELD_W(s32, scale_va, 0x00u, 0x1000);
        DS_FIELD_W(s32, scale_va, 0x04u, 0x1000);
        DS_FIELD_W(s32, scale_va, 0x08u, 0x1000);
        DS_FIELD_W(u16, rot_va, 0x00u, 0u);
        DS_FIELD_W(u16, rot_va, 0x02u, 0u);
        DS_FIELD_W(u16, rot_va, 0x04u, 0u);
        func_020accac(m_va, pos_va, rot_va, scale_va);
        obj = func_020179b4(obj, 0x400, 0, (s32) m_va);
    }
    ds_stack_restore(mark);
    return obj;
}
