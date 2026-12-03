/* Converted from lsw2-cpp (func_02038c64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

void func_02038c64(ds_ptr arg0) {
    s32 sp[0x4c];
    void *r5 = arg0;
    u8 r0 = *(u8 *)(r5 + 0xd);
    
    if (r0 > 10) {
        goto Lend;
    }
    if (r0 <= 10) {
        /* jump table */
    }
    if (r0 == 0) goto L0;
    if (r0 == 1) goto L1;
    if (r0 == 2) goto L2;
    if (r0 == 3) goto L3;
    if (r0 == 4) goto L4;
    if (r0 == 5) goto L5;
    if (r0 == 6) goto L6;
    if (r0 == 7) goto L7;
    if (r0 == 8) goto L8;
    if (r0 == 9) goto L9;
    if (r0 == 10) goto L10;
    goto Lend;
L0:
L1: {
        void *r4;
        void *v;
        Vec3 *sp_f4 = (Vec3 *)((u8 *)sp + 0xf4);
        Vec3 *sp_e8 = (Vec3 *)((u8 *)sp + 0xe8);
        Vec3 *sp_dc = (Vec3 *)((u8 *)sp + 0xdc);
        Vec3 *sp_124 = (Vec3 *)((u8 *)sp + 0x124);
        if (*(void **)(*(void **)((u8 *)DS_GLOBAL(ds_ptr, data_02106d90) + 0xad0) + 0x10) != 0) {
            func_0209d068(*(u32 *)(r5 + 4), *(const u8 **)(r5 + 0x18));
        }
        if (*(void **)(r5 + 0x18) != 0) {
            func_0201812c(*(u32 *)(r5 + 4), (void *)(*(u32 *)(r5 + 0x18) + 0xb0), 0);
        } else {
            func_0201812c(*(u32 *)(r5 + 4), (void *)(*(u32 *)(r5 + 0x14) + 0xb0), 0);
        }
        r4 = *(void **)(r5 + 4);
        *(u16 *)(r4 + 0x600 + 0xb4) = *(u16 *)(r4 + 0xca);
        *(u16 *)((u8 *)sp + 0x42) = *(u16 *)(r4 + 0xca);
        if (*(u8 *)(r4 + 0xd0) != 0) {
            *(u8 *)(r4 + 0xd1) = 1;
            *(u8 *)(r4 + 0xd0) = 0;
            func_01ffa6f8(r4 + 0x8c, r4 + 0xc8);
        }
        sp_e8->x = 0; sp_e8->y = 0x6000; sp_e8->z = 0x1000;
        func_01ffa958((s32 *)sp_f4, (void *)(r4 + 0x8c), (s32 *)sp_e8);
        if ((void *)sp_f4 != (void *)(r5 + 0x30)) {
            *(s32 *)(r5 + 0x30) = sp_f4->x;
            *(s32 *)(r5 + 0x34) = sp_f4->y;
            *(s32 *)(r5 + 0x38) = sp_f4->z;
        }
        r4 = *(void **)(r5 + 4);
        sp_124->x = *(s32 *)(r4 + 0xb8) + *(s32 *)(r5 + 0x38);
        sp_124->y = *(s32 *)(r4 + 0xb4) + *(s32 *)(r5 + 0x34);
        sp_124->z = *(s32 *)(r4 + 0xb0) + *(s32 *)(r5 + 0x30);
        v = func_0205e80c(0x1d4, 1, 4);
        if (v != 0) {
            if (*(u32 *)(*(void **)(r5 + 4) + 8) & 0x80000000) {
                func_02001a78(v, 0, 0x2d);
            } else {
                func_02001a78(v, 1, 0x2d);
            }
        }
        *(void **)(r5 + 0x1c) = v;
        if ((void *)(v + 0x1bc) != (void *)sp_124) {
            *(s32 *)(v + 0x1bc) = sp_124->x;
            *(s32 *)(v + 0x1c0) = sp_124->y;
            *(s32 *)(v + 0x1c4) = sp_124->z;
        }
        if ((void *)(v + 0x1c8) != (void *)sp_124) {
            *(s32 *)(v + 0x1c8) = sp_124->x;
            *(s32 *)(v + 0x1cc) = sp_124->y;
            *(s32 *)(v + 0x1d0) = sp_124->z;
        }
        func_02001b28(v);
        *(s32 *)(r5 + 0x2c) = 0xf;
        {
            void *r1p = *(void **)(r5 + 0x14);
            sp_dc->x = FX_Div(*(s32 *)(r1p + 0xb0) - sp_124->z, 0xf000);
            sp_dc->y = FX_Div(*(s32 *)(r1p + 0xb4) - sp_124->y, 0xf000);
            sp_dc->z = FX_Div(*(s32 *)(r1p + 0xb8) - sp_124->x, 0xf000);
        }
        if ((void *)(r5 + 0x20) != (void *)sp_dc) {
            *(s32 *)(r5 + 0x20) = sp_dc->x;
            *(s32 *)(r5 + 0x24) = sp_dc->y;
            *(s32 *)(r5 + 0x28) = sp_dc->z;
        }
        *(s32 *)((u8 *)sp + 0) = 0;
        ((void (*)(void *, s32, s32, s32))*(void ***)(*(void **)(r5 + 4)))[0x24/4](*(void **)(r5 + 4), 1, 1, 0x5d);
        func_020b95bc(*(void **)(r5 + 4), 0x3f);
        {
            void *r0p = *(void **)(r5 + 4);
            void *r2p = (u8 *)r0p + 0x60;
            void *r1p = DS_ADDR(data_020ff9b4);
            if (r2p != r1p) {
                *(s32 *)r2p = *(s32 *)r1p;
                *(s32 *)(r2p + 4) = *(s32 *)(r1p + 4);
                *(s32 *)(r2p + 8) = *(s32 *)(r1p + 8);
            }
        }
        *(u8 *)(*(void **)(r5 + 4) + 0x6ba) = 1;
        *(u8 *)(r5 + 0xd) = 7;
        return;
    }
L2:
L3:
L4:
L5:
L6:
L7:
L8:
L9:
L10:
Lend:
    *(u8 *)(r5 + 0xd) = 10;
    return;
}
