/* Converted from lsw2-cpp (func_02058b6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable classes Entity/Dispatcher to DS_VCALL. */

void func_02058b6c(ds_ptr unused, ds_ptr p_va)
{
    ds_ptr g_flags;
    ds_ptr dispatcher;
    ds_ptr holder;
    ds_ptr e;
    ds_ptr src;
    ds_ptr base;
    u32 i;

    DS_UNUSED(unused);

    /* Func_02086e4c(&data_02104d90, p->f0);  zero -> return. */
    if (func_02086e4c((s32)DS_ADDR(data_02104d90), (u32)DS_FIELD_R(u8, p_va, 0x0)) == 0) {
        return;
    }

    /* Dispatcher global: vtable slot 0x1c, receiver = *data_021092f4. */
    if ((DS_FIELD_R(u32, DS_ADDR(data_027e02a8), 0x0) & 0x40u) != 0) {
        dispatcher = DS_FIELD_R(ds_ptr, DS_ADDR(data_021092f4), 0x0);
        /* ldr r0,[dispatcher,#0]; ldr r1,[r1,#0x1c]; blx r1 */
        if (DS_VCALL(dispatcher, 0x1Cu, s32 (*)(ds_ptr), dispatcher) != 0) {
            return;
        }
    }

    /* ldr r0,[data_02102900,#4]; ldr r0,[r0,#4]; cmp r0,#0x1c */
    holder = DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 0x4);
    if ((DS_FIELD_R(u32, DS_ADDR(data_027e02a8), 0x0) & 0x40u) != 0) {
        if (DS_FIELD_R(u32, holder, 0x4) == 0x1Cu) {
            return;
        }
        {
            ds_ptr mark = ds_stack_mark();
            ds_ptr buf = ds_stack_alloc(28u);
            /* Params fields at buf+0/+2/+4/+5/+6, widths half/byte per ARM. */
            DS_FIELD_W(u8, buf, 0x4, DS_FIELD_R(u8, p_va, 0x0));
            DS_FIELD_W(u16, buf, 0x2, DS_FIELD_R(u8, p_va, 0x3));
            DS_FIELD_W(u8, buf, 0x5, DS_FIELD_R(u8, p_va, 0x1));
            DS_FIELD_W(u8, buf, 0x6, DS_FIELD_R(u8, p_va, 0x1));
            DS_FIELD_W(u16, buf, 0x0, DS_FIELD_R(u8, p_va, 0x2));
            func_020b04f0(DS_ADDR(data_0210794c), 0x33, buf, 0xFF);
            ds_stack_restore(mark);
        }
        return;
    }

    if (DS_FIELD_R(u32, holder, 0x4) == 0x1Cu) {
        return;
    }

    g_flags = DS_ADDR(data_02104d90);
    DS_FIELD_W(u32, g_flags, 0x0, (DS_FIELD_R(u32, g_flags, 0x0) & ~(u32)0x1u) | (u32)0x1u);

    base = DS_ADDR(data_0210930c);
    src = DS_ADDR(data_020ff9b4);
    for (i = 0; i < 4; i++) {
        e = DS_FIELD_R(ds_ptr, base + (u32)i * 4u, 0x4C);
        if (e == 0) {
            continue;
        }
        DS_FIELD_W(u8, e, 0x5D6, 1);
        /* vcall: r0=e, r1=0, r2=0, r3=1, [sp]=0 */
        DS_VCALL(e, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), e, 0, 0, 1, 0);
        if (e + (u32)0x60u != src) {
            DS_FIELD_W(u32, e, 0x60, DS_FIELD_R(u32, src, 0x0));
            DS_FIELD_W(u32, e, 0x64, DS_FIELD_R(u32, src, 0x4));
            DS_FIELD_W(u32, e, 0x68, DS_FIELD_R(u32, src, 0x8));
        }
    }

    game_state_queue_slot_message((s32)DS_ADDR(data_02102900), 1, 0x17, 5,
                  DS_FIELD_R(u8, p_va, 0x0), DS_FIELD_R(u8, p_va, 0x1),
                  DS_FIELD_R(u8, p_va, 0x1), DS_FIELD_R(u8, p_va, 0x2),
                  DS_FIELD_R(u8, p_va, 0x3));
}
