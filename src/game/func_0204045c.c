/* Converted from lsw2-cpp (func_0204045c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

extern u32 data_020fe1f0;

void func_0204045c(ds_ptr arg0) {
    void *r11;
    void *r10;
    void *r9;
    void *r8;
    void *r7;
    void *r6;
    void *r5;
    void *r4;
    void *r3;
    void *r2;
    void *r1;
    void *r0;
    u8 sp_buf[0x2a8];
    u8 *sp = sp_buf;
    
    *(void **)(sp + 4) = arg0;
    r4 = *(void **)(arg0 + 0x10);
    
    func_02027ffc((u8 *)r4 + 0x48);
    func_02028550((u8 *)r4 + 0x5c);
    
    if (*(s32 *)((u8 *)r4 + 0x74) == 0) {
        s32 sp_a0[3];
        r0 = *(void **)((u8 *)r4 + 0xc);
        r1 = *(void **)((u8 *)r0 + 0xb4);
        func_0200d6d0(sp_a0, r1, (u8 *)r4 + 0x78);
        r0 = *(void **)((u8 *)r4 + 0xc);
        if ((*(s32 *)((u8 *)r0 + 0xb0) == sp_a0[0]) && 
            (*(s32 *)((u8 *)r0 + 0xb4) == sp_a0[1]) && 
            (*(s32 *)((u8 *)r0 + 0xb8) == sp_a0[2])) {
            r1 = 0;
        } else {
            r1 = 1;
        }
        if (r1 != 0) {
            if ((s32)sp_a0 != (s32)((u8 *)r0 + 0xb0)) {
                *(s32 *)((u8 *)r0 + 0xb0) = sp_a0[0];
                *(s32 *)((u8 *)r0 + 0xb4) = sp_a0[1];
                *(s32 *)((u8 *)r0 + 0xb8) = sp_a0[2];
            }
            *(u8 *)((u8 *)r0 + 0xd1) = 1;
        }
        *(s32 *)((u8 *)r4 + 0x58) += 0x14000;
    } else if (*(s32 *)((u8 *)r4 + 0x74) == 1) {
        *(s32 *)((u8 *)r4 + 0x20) += 0x14000;
    }
    
    switch (*(s32 *)((u8 *)r4 + 0x0)) {
    case 0: goto L0;
    case 1: goto L1;
    case 2: goto L2;
    case 3: goto L3;
    case 4: goto L4;
    case 5: goto L5;
    case 6: goto L6;
    default: goto Lend;
    }
    
L0:
    r5 = 0;
    r6 = 0;
    if (*(u8 *)((u8 *)(*(void **)((u8 *)r4 + 0x8)) + 0xc) & 2) {
        r1 = *(void **)(*(void **)DS_ADDR(data_020fe1ec) + 0x4c);
        r0 = *(void **)((u8 *)r4 + 0xc);
        if (func_02028068(r0, r1) != 0) {
            r6 = 1;
        }
    }
    if (r6 != 0 && *(s32 *)((u8 *)r4 + 0x0) != 5) {
        r5 = 1;
    }
    if (r5 != 0) {
        r1 = *(void **)(*(void **)DS_ADDR(data_020fe1ec) + 0x4c);
        r0 = *(void **)((u8 *)r4 + 0xc);
        func_0202817c(r0, r1);
        *(s32 *)((u8 *)r4 + 0x0) = 5;
        *(s32 *)((u8 *)r4 + 0x44) = 0x2d;
        goto Lend;
    }
    {
        s32 sp_64;
        r2 = *(void **)(*(void **)DS_ADDR(data_020fe1ec) + 0x4c);
        r1 = *(void **)((u8 *)r4 + 0xc);
        r0 = &sp_64;
        func_02029324(r0, r1, r2, 0);
        if (sp_64 < 0x8000) {
            *(s32 *)((u8 *)r4 + 0x0) = 2;
            goto Lend;
        }
    }
    if (func_0202925c((u8 *)r4 + 0x20) == 0) {
        goto Lend;
    }
    goto Lend;
    
L1:
    *(s32 *)((u8 *)r4 + 0x44) -= 1;
    if (*(s32 *)((u8 *)r4 + 0x44) <= 0) {
        *(s32 *)((u8 *)r4 + 0x0) = 0;
    }
    goto Lend;
    
L2:
L3:
L4:
L5:
L6:
Lend:
    r0 = *(void **)(sp + 4);
    if ((*(u8 *)((u8 *)r0 + 0xc) & 2) == 0) {
        return;
    }
    r0 = *(void **)(sp + 4);
    r1 = *(void **)((u8 *)r0 + 4);
    r0 = (u8 *)r1 + 0xce + 0x500;
    func_0204a62c(r0);
    return;
}
