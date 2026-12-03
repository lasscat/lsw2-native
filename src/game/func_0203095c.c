/* Converted from lsw2-cpp (func_0203095c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0203095c(ds_ptr arg0, u32 arg1, s32 arg2) {
    void *r5 = arg0;
    void *r0 = *(void **)((u8 *)r5 + 4);
    void *vt;
    void (*fn)(void *, u32, u32, u32);
    u32 sp0;
    void *r1;
    u16 r2h;
    void *r1b;
    u16 r1h2;
    s32 r1b2;
    u16 r1h3;
    void *r0b;
    void *r1c;
    u16 r4h;
    void *r3t;
    u16 ang;
    s32 r1t;
    s32 idx;
    s32 r6v;
    s32 r4v;
    s32 sp8 = 0;
    s32 spc = 0;
    u32 r7t = 0x3fd00000;
    u32 r7t2 = 0x3fe80000;
    s64 tmp6;
    s32 r6r;
    s64 tmp4;
    s32 r4r;

    (void)arg1;

    if (*(u8 *)((u8 *)r0 + 0x6bb) == 0x56) {
        if (*(u16 *)((u8 *)r0 + 0x182) == 7) {
            goto L_tail;
        }
        {
            sp0 = 1;
            r0 = *(void **)((u8 *)r5 + 4);
            vt = *(void **)r0;
            fn = *(void (**)(void *, u32, u32, u32))((u8 *)vt + 0x24);
            fn(r0, 7, 1, 1);
            (void)sp0;
        }
        goto L_tail;
    }

    if (arg2 < 0) {
        r1 = (void *)((u8 *)r0 + 0x100);
        if (*(u16 *)((u8 *)r1 + 0x82) == 0x2f) {
            r2h = *(u16 *)((u8 *)r1 + 0x4e);
            if (((r2h << 30) >> 31) != 1) {
                *(u16 *)((u8 *)r1 + 0x4e) = r2h | 8;
                {
                    sp0 = 1;
                    r0 = *(void **)((u8 *)r5 + 4);
                    vt = *(void **)r0;
                    fn = *(void (**)(void *, u32, u32, u32))((u8 *)vt + 0x24);
                    fn(r0, *(u16 *)((u8 *)r0 + 0x182), 0, 0);
                    (void)sp0;
                }
                goto L_tail;
            }
        }
        {
            sp0 = 0;
            vt = *(void **)r0;
            fn = *(void (**)(void *, u32, u32, u32))((u8 *)vt + 0x24);
            fn(r0, 0x30, 0, 0);
            (void)sp0;
        }
        goto L_tail;
    } else if (arg2 > 0) {
        r1 = (void *)((u8 *)r0 + 0x100);
        if (*(u16 *)((u8 *)r1 + 0x82) == 0x30) {
            r2h = *(u16 *)((u8 *)r1 + 0x4e);
            if (((r2h << 30) >> 31) != 1) {
                *(u16 *)((u8 *)r1 + 0x4e) = r2h | 8;
                {
                    sp0 = 1;
                    r0 = *(void **)((u8 *)r5 + 4);
                    vt = *(void **)r0;
                    fn = *(void (**)(void *, u32, u32, u32))((u8 *)vt + 0x24);
                    fn(r0, 0x30, 0, 0);
                    (void)sp0;
                }
                goto L_tail;
            }
        }
        {
            sp0 = 0;
            r0 = *(void **)((u8 *)r5 + 4);
            vt = *(void **)r0;
            fn = *(void (**)(void *, u32, u32, u32))((u8 *)vt + 0x24);
            fn(r0, 0x2f, 0, 0);
            (void)sp0;
        }
        goto L_tail;
    } else {
        r0b = *(void **)((u8 *)r5 + 4);
        r1c = (void *)((u8 *)r0b + 0x100);
        r4h = *(u16 *)((u8 *)r1c + 0x82);
        if (r4h == 7) {
            goto L_tail;
        }
        if (r4h == 0x2f || r4h == 0x30 || r4h == 0x32) {
            {
                sp0 = 0;
                r0 = r0b;
                vt = *(void **)r0;
                fn = *(void (**)(void *, u32, u32, u32))((u8 *)vt + 0x24);
                fn(r0, 6, 0, 0);
                (void)sp0;
            }
            func_0209f9d8((void *)((u8 *)r0b + 0xd4));
            goto L_tail;
        }
        if (r4h == 0xb) {
            r1b = (void *)((u8 *)r0b + 0x100);
            r1h2 = *(u16 *)((u8 *)r1b + 0x4e);
            if (((r1h2 << 30) >> 31) != 1) {
                r1b2 = (s32)r1h2 << 0x1c;
                r1b2 = r1b2 >> 0x1f;
                if (r1b2 != 1) {
                    *(u16 *)((u8 *)r1b + 0x4e) = r1h2 | 8;
                    {
                        sp0 = 1;
                        r0 = *(void **)((u8 *)r5 + 4);
                        vt = *(void **)r0;
                        fn = *(void (**)(void *, u32, u32, u32))((u8 *)vt + 0x24);
                        r1h3 = *(u16 *)((u8 *)((u8 *)r0 + 0x100) + 0x82);
                        fn(r0, r1h3, 1, 1);
                        (void)sp0;
                    }
                    goto L_tail;
                }
            }
        }
        {
            sp0 = 0;
            r0 = r0b;
            vt = *(void **)r0;
            fn = *(void (**)(void *, u32, u32, u32))((u8 *)vt + 0x24);
            fn(r0, 1, 0, 0);
            (void)sp0;
        }
        goto L_tail;
    }

L_tail:
    r3t = *(void **)((u8 *)r5 + 4);
    ang = *(u16 *)((u8 *)r3t + 0xca);
    r1t = *(s32 *)((u8 *)r5 + 0x10);
    idx = (s32)ang >> 4;
    r6v = DS_ADDR(data_020f88c4)[idx * 2];
    r4v = DS_ADDR(data_020f88c4)[idx * 2 + 1];
    sp8 = 0;
    spc = 0;
    tmp6 = ((s64)r1t * (s64)r6v + 0x800) >> 12;
    r6r = (s32)(tmp6 & 0xFFFFF) | ((s32)(tmp6 >> 32) << 20);
    func_02007f24(0, &sp8, r6r, r7t);
    tmp4 = ((s64)r1t * (s64)r4v + 0x800) >> 12;
    r4r = (s32)(tmp4 & 0xFFFFF) | ((s32)(tmp4 >> 32) << 20);
    func_02007f24(0, &spc, r4r, r7t2);
    func_02030d88(r5);
}
