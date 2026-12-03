/* Converted from lsw2-cpp (func_02048ac8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02048ac8(ds_ptr arg0) {
    u8 *r6 = arg0;
    u32 r4 = 0;
    u32 r5 = 0;
    void *r0 = 0;
    void *r1 = 0;
    void *r2 = 0;
    void *r1b = 0;
    void *r3 = 0;
    void *r4p = 0;
    u16 r1h = 0;
    s32 r0v = 0;
    u16 sp24 = 0, sp22 = 0, sp20 = 0, sp1c = 0, sp1a = 0, sp18 = 0, sp16 = 0, sp14 = 0, sp12 = 0, sp10 = 0, sp0e = 0, sp0c = 0, sp08 = 0, sp04 = 0, sp1e = 0;
    u8 r2b = 0;
    u32 r0v2 = 0;
    u16 r0h2 = 0;
    u8 bb = 0;
    u32 r3v = 0;
    
    if (!(r6[0xc] & 0x2)) {
        return;
    }
    
    r0 = *(void **)(r6 + 4);
    r2 = (u8 *)r0 + 0xb0;
    r1 = (u8 *)r0 + 0x6a0;
    if (r1 != r2) {
        *(u32 *)r1 = *(u32 *)r2;
        *(u32 *)(r1 + 4) = *(u32 *)(r2 + 4);
        *(u32 *)(r1 + 8) = *(u32 *)(r2 + 8);
    }
    
    if (r6[0x1e] & 0x2) {
        goto L_b0;
    }
    
    r0 = *(void **)(r6 + 4);
    r1h = *(u16 *)((u8 *)r0 + 0x500 + 0xd2);
    if (r1h & 0x2) {
        func_0202ff38(r6);
        goto L_b0;
    }
    if (r6[0x30] == 1) {
        if (r6[0x1c] != 0) {
            if (r1h & 0x80) {
                func_0202ff38(r6);
                goto L_b0;
            }
        } else {
            if (r1h & 0x40) {
                func_0202ff38(r6);
                goto L_b0;
            }
        }
    }
    
L_b0:
    if (r6[0x1e] & 0x2) {
        func_02030038(r6);
        goto L_244;
    }
    if (r6[0x30] == 0) goto L_e0;
    if (r6[0x30] == 1) goto L_1ac;
    goto L_244;
    
L_e0:
    r0 = *(void **)(r6 + 4);
    sp24 = *(u16 *)((u8 *)r0 + 0xca);
    if (func_0204a590(r6, &sp24)) {
        r1b = *(void **)(r6 + 4);
        sp10 = sp24;
        func_0204a5bc((s16 *)&sp20, (u8 *)r1b + 0xce + 0x500);
        sp22 = sp10 + sp20;
        sp0e = sp22;
        sp24 = sp22;
    }
    r1 = *(void **)(r6 + 4);
    r0v = (s32)(s16)sp24 - (s32)(s16)*(u16 *)((u8 *)r1 + 0xca);
    if (r0v < 0) r0v = -r0v;
    sp0c = *(u16 *)((u8 *)r1 + 0xca);
    if ((u32)r0v < 0x6aaa) {
        func_0202ff38(r6);
        func_02030038(r6);
        goto L_244;
    }
    {
        u16 t = sp24;
        u32 *p = (u32 *)((u8 *)&t - 4);
        *p = t;
        func_02030540(r6, r4, *p);
    }
    goto L_244;
    
L_1ac:
    r4 = 0;
    r2b = r6[0x1c];
    r3 = *(void **)(r6 + 4);
    r0v2 = (r2b != 0) ? 0x40 : 0x80;
    r0h2 = *(u16 *)((u8 *)r3 + 0x500 + 0xce);
    if (r0h2 & (u16)(r0v2 << 8)) {
        r5 = 1;
    } else {
        r5 = 0;
    }
    if (r0h2 & 0x20) {
        r4 = 1;
    } else if (r0h2 & 0x10) {
        r4 = r4 - 1;
    }
    r3 = *(void **)(r6 + 4);
    r1 = (u8 *)r3 + 0xce + 0x500;
    sp1a = 0x8000;
    sp1e = 0x8000;
    func_0204a5bc((s16 *)&sp1c, r1);
    sp1e = sp1c - sp1a;
    *(u16 *)(r6 + 0x18) = sp1e;
    func_02030670(r6, r5, r4, (s32)(s16)sp1e);
    goto L_244;
    
L_244:
    if (r6[0x31] != 0) {
        r6[0x31] = r6[0x31] - 1;
    }
    if (r6[0x1f] == 0) {
        goto L_25c;
    }
    r6[0x1f] = r6[0x1f] - 1;
    goto L_300;
    
L_25c:
    r2 = *(void **)(r6 + 4);
    r1h = *(u16 *)((u8 *)r2 + 0x500 + 0xd2);
    if (r1h & 0x800) {
        goto L_28c;
    }
    if (*(u16 *)((u8 *)r2 + 0x500 + 0xce) & 0x800) {
        if (r6[0x31] == 0) {
            goto L_300;
        }
    }
L_28c:
    r2 = *(void **)(r6 + 4);
    bb = ((u8 *)r2)[0x6bb];
    r3v = 1;
    if (bb == 0x58) {
        if (r6[0x1e] & 0x1) {
            r3v = 0;
        } else {
            r3v = 1;
        }
    } else {
        r3v = 1;
    }
    sp16 = 0x1555;
    sp18 = (u16)r5;
    sp08 = (u16)r5;
    sp04 = sp16;
    func_0203180c(r6, 6, 0x64, (s32)r3v, *(u32 *)&sp04, *(u32 *)&sp08);
    func_0202fbbc(r6, -1, -1);
    r6[0x1f] = 4;
    r6[0x31] = 8;
    goto L_300;
    
L_300:
    if (func_0202fb90(r6, 2) == 0) {
        goto L_388;
    }
    if (r6[0x20] != 0) {
        r6[0x20] = r6[0x20] - 1;
        goto L_388;
    }
    r0 = *(void **)(r6 + 4);
    if (*(u16 *)((u8 *)r0 + 0x500 + 0xd2) & 0x1) {
        sp14 = 0x18e3;
        sp12 = 0x1555;
        func_0203180c(r6, 6, 50, 1, (u32)sp12, (u32)sp14);
        func_0202fcc8(r6);
        r6[0x20] = 8;
        goto L_388;
    }
    goto L_388;
    
L_388:
    r4p = *(void **)(r6 + 0x34);
    r0 = *(void **)(r6 + 4);
    if (r4p != 0) {
        if (*(u16 *)((u8 *)r0 + 0x500 + 0xd2) & 0x1) {
            goto L_3bc;
        }
        if ((*(u32 *)(*(void **)r4p + 8)) & 0x802) {
            goto L_3e4;
        }
        goto L_440;
    } else {
        if (*(u16 *)((u8 *)r0 + 0x500 + 0xd2) & 0x1) {
            goto L_3fc;
        }
        goto L_440;
    }
L_3bc:
    func_0204a0c4(r4p);
    func_0205e84c((s32)r4p);
    *(void **)(r6 + 0x34) = 0;
    return;
L_3e4:
    func_02049180(r6);
    return;
L_3fc:
    if (func_0202fb90(r6, 4) == 0) {
        goto L_440;
    }
    {
        void *p = func_02048f44(r6);
        if (p == 0) {
            return;
        }
        func_02048fd4(r6);
        func_02049180(r6);
        return;
    }
L_440:
    r0 = *(void **)(r6 + 4);
    if ((*(u16 *)((u8 *)r0 + 0x500 + 0xd2) & 0x1) && *(u32 *)((u8 *)r0 + 0x6ac) != 0) {
    } else {
        return;
    }
    func_02007268(r6);
    return;
}
