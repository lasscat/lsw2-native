/* Converted from lsw2-cpp (func_02048ac8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02048ac8(ds_ptr arg0) {
    ds_ptr r6 = arg0;
    u32 r4 = 0u;
    u32 r5 = 0u;
    ds_ptr r0 = 0u;
    ds_ptr r1 = 0u;
    ds_ptr r2 = 0u;
    ds_ptr r3 = 0u;
    ds_ptr r4p = 0u;
    u16 r1h = 0u;
    s32 r0v = 0;
    u16 sp24 = 0u;
    u16 sp20 = 0u;
    u16 sp1c = 0u;
    u16 sp1e = 0u;
    u8 r2b = 0u;
    u32 r0v2 = 0u;
    u16 r0h2 = 0u;
    u8 bb = 0u;
    s32 r3v = 0;

    if (!(DS_FIELD_R(u8, r6, 0xcu) & 0x2u)) {
        return;
    }

    r0 = DS_FIELD_R(ds_ptr, r6, 0x4u);
    r2 = r0 + 0xb0u;
    r1 = r0 + 0x6a0u;
    if (r1 != r2) {
        DS_FIELD_W(u32, r1, 0x0u, DS_FIELD_R(u32, r2, 0x0u));
        DS_FIELD_W(u32, r1, 0x4u, DS_FIELD_R(u32, r2, 0x4u));
        DS_FIELD_W(u32, r1, 0x8u, DS_FIELD_R(u32, r2, 0x8u));
    }

    if (DS_FIELD_R(u8, r6, 0x1eu) & 0x2u) {
        goto L_b0;
    }

    r0 = DS_FIELD_R(ds_ptr, r6, 0x4u);
    r1h = DS_FIELD_R(u16, r0, 0x5d2u);
    if (r1h & 0x2u) {
        func_0202ff38(r6);
        goto L_b0;
    }
    if (DS_FIELD_R(u8, r6, 0x30u) == 1u) {
        if (DS_FIELD_R(u8, r6, 0x1cu) != 0u) {
            if (r1h & 0x80u) {
                func_0202ff38(r6);
                goto L_b0;
            }
        } else {
            if (r1h & 0x40u) {
                func_0202ff38(r6);
                goto L_b0;
            }
        }
    }

L_b0:
    if (DS_FIELD_R(u8, r6, 0x1eu) & 0x2u) {
        func_02030038(r6);
        goto L_244;
    }
    if (DS_FIELD_R(u8, r6, 0x30u) == 0u) {
        goto L_e0;
    }
    if (DS_FIELD_R(u8, r6, 0x30u) == 1u) {
        goto L_1ac;
    }
    goto L_244;

L_e0: {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr sp24_va = ds_stack_alloc(2u);
    ds_ptr sp20_va = ds_stack_alloc(2u);
    r0 = DS_FIELD_R(ds_ptr, r6, 0x4u);
    sp24 = DS_FIELD_R(u16, r0, 0xcau);
    *DS_PTR(u16, sp24_va) = sp24;
    r4 = (u32)func_0204a590(r0 + 0x5ceu, sp24_va);
    sp24 = *DS_PTR(u16, sp24_va);
    if (r4 != 0u) {
        ds_ptr r1b = DS_FIELD_R(ds_ptr, r6, 0x4u);
        u16 sp10 = sp24;
        func_0204a5bc(sp20_va, r1b + 0x5ceu);
        sp20 = *DS_PTR(u16, sp20_va);
        sp24 = (u16)(sp10 + sp20);
    }
    ds_stack_restore(sp_mark);
    r1 = DS_FIELD_R(ds_ptr, r6, 0x4u);
    r0v = (s32)(s16)(u16)(sp24 - DS_FIELD_R(u16, r1, 0xcau));
    if (r0v < 0) {
        r0v = -r0v;
    }
    if (r0v >= 0x6aaa) {
        func_0202ff38(r6);
        func_02030038(r6);
        goto L_244;
    }
    func_02030540(r6, r4, sp24);
    goto L_244;
}

L_1ac: {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr sp1c_va = ds_stack_alloc(2u);
    r4 = 0u;
    r2b = DS_FIELD_R(u8, r6, 0x1cu);
    r3 = DS_FIELD_R(ds_ptr, r6, 0x4u);
    r0v2 = (r2b != 0u) ? 0x40u : 0x80u;
    r0h2 = DS_FIELD_R(u16, r3, 0x5ceu);
    if (r0h2 & (u16)r0v2) {
        r5 = 1u;
    } else {
        r5 = 0u;
    }
    if (r0h2 & 0x20u) {
        r4 = 1u;
    } else if (r0h2 & 0x10u) {
        r4 = r4 - 1u;
    }
    if (r2b == 0u) {
        r4 = (u32)(-(s32)r4);
    }
    r3 = DS_FIELD_R(ds_ptr, r6, 0x4u);
    r1 = r3 + 0x5ceu;
    func_0204a5bc(sp1c_va, r1);
    sp1c = *DS_PTR(u16, sp1c_va);
    ds_stack_restore(sp_mark);
    sp1e = (u16)(sp1c - 0x8000u);
    DS_FIELD_W(u16, r6, 0x18u, sp1e);
    func_02030670(r6, r5, (s32)r4);
    goto L_244;
}

L_244:
    if (DS_FIELD_R(u8, r6, 0x31u) != 0u) {
        DS_FIELD_R(u8, r6, 0x31u) -= 1u;
    }
    if (DS_FIELD_R(u8, r6, 0x1fu) == 0u) {
        goto L_25c;
    }
    DS_FIELD_R(u8, r6, 0x1fu) -= 1u;
    goto L_300;

L_25c:
    r2 = DS_FIELD_R(ds_ptr, r6, 0x4u);
    r1h = DS_FIELD_R(u16, r2, 0x5d2u);
    if (r1h & 0x800u) {
        goto L_28c;
    }
    if (!(DS_FIELD_R(u16, r2, 0x5ceu) & 0x800u)) {
        goto L_300;
    }
    if (DS_FIELD_R(u8, r6, 0x31u) != 0u) {
        goto L_300;
    }
L_28c:
    r2 = DS_FIELD_R(ds_ptr, r6, 0x4u);
    bb = DS_FIELD_R(u8, r2, 0x6bbu);
    r3v = 1;
    if (bb == 0x58u) {
        if (DS_FIELD_R(u8, r6, 0x1eu) & 0x1u) {
            r3v = 0;
        } else {
            r3v = 1;
        }
    }
    {
        ds_ptr ret = func_0203180c(r6, 6u, 0x64, r3v, 0, 0x1555);
        func_0202fbbc(r6, (s32)ret, -1);
    }
    DS_FIELD_W(u8, r6, 0x1fu, 4u);
    DS_FIELD_W(u8, r6, 0x31u, 8u);
    goto L_300;

L_300:
    if (func_0202fb90(r6, 2) == 0) {
        goto L_388;
    }
    if (DS_FIELD_R(u8, r6, 0x20u) != 0u) {
        DS_FIELD_R(u8, r6, 0x20u) -= 1u;
        goto L_388;
    }
    r0 = DS_FIELD_R(ds_ptr, r6, 0x4u);
    if (DS_FIELD_R(u16, r0, 0x5d2u) & 0x1u) {
        ds_ptr ret = func_0203180c(r6, 6u, 50, 1, 0x18e3, 0x1555);
        func_0202fcc8(r6, ret);
        DS_FIELD_W(u8, r6, 0x20u, 8u);
        goto L_388;
    }
    goto L_388;

L_388:
    r4p = DS_FIELD_R(ds_ptr, r6, 0x34u);
    r0 = DS_FIELD_R(ds_ptr, r6, 0x4u);
    if (r4p != 0u) {
        if (DS_FIELD_R(u16, r0, 0x5d2u) & 0x1u) {
            goto L_3bc;
        }
        if (DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, r4p, 0x0u), 0x8u) & 0x802u) {
            goto L_3bc;
        }
        goto L_3e4;
    } else {
        if (DS_FIELD_R(u16, r0, 0x5d2u) & 0x1u) {
            goto L_3fc;
        }
        goto L_440;
    }
L_3bc:
    func_0204a0c4(r4p);
    func_0205e84c((s32)r4p);
    DS_FIELD_W(ds_ptr, r6, 0x34u, 0u);
    return;
L_3e4:
    func_02049180(r6);
    return;
L_3fc:
    if (func_0202fb90(r6, 4) == 0) {
        goto L_440;
    }
    {
        ds_ptr p = func_02048f44(r6);
        if (p == 0u) {
            return;
        }
        func_02048fd4(r6, (s32)p);
        func_02049180(r6);
        return;
    }
L_440:
    r0 = DS_FIELD_R(ds_ptr, r6, 0x4u);
    if ((DS_FIELD_R(u16, r0, 0x5d2u) & 0x1u) && DS_FIELD_R(u32, r0, 0x6acu) != 0u) {
        func_02007268(r0);
    }
}
