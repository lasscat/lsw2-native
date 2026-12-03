/* Converted from lsw2-cpp (func_02043448) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02043448(ds_ptr arg0) {
    void *r3 = 0, *r4 = 0, *r5 = 0, *r6 = 0, *r7 = arg0, *r8 = 0, *r9 = 0, *r10 = 0, *r11 = 0;
    u8 sp[0x248];
    r6 = *(void **)((char *)r7 + 0x10);
    r0 = *(void **)((char *)DS_ADDR(data_0210930c) + 4);
    r5 = *(void **)((char *)r0 + 0x4c);

    func_02027ffc((void *)((char *)r6 + 4));
    *(s32 *)((char *)r6 + 0x1c) += 0x1e000;
    if (func_02043148(r5)) {
        void *t = *(void **)((char *)(*(void **)((char *)r6 + 0x10)) + 0x18);
        if (t != 0) {
            *(s32 *)((char *)r6 + 0x18) = (s32)t + 0x6000;
        } else {
            *(s32 *)((char *)r6 + 0x18) = 0;
        }
    } else {
        *(s32 *)((char *)r6 + 0x18) = 0;
    }

    if (func_02043118((s32)*(u16 *)((char *)(*(void **)((char *)r6 + 0x10)) + 0x182))) {
        *(s32 *)((char *)r6 + 0x1c) = 0;
    }

    {
        u8 t = *(u8 *)((char *)(*(void **)((char *)r6 + 0xc)) + 0xc);
        void *r4v = 0;
        void *r5v = 0;
        if (t & 2) {
            if (func_02043148(r5)) {
                r5v = (void *)1;
            }
        }
        if (r5v == 0 && *(s32 *)((char *)r6 + 0) != 5) {
            r4v = (void *)1;
        }
        if (r4v != 0) {
            if (func_02043148(r5)) {
                *(s32 *)((char *)r6 + 0) = 5;
                *(s32 *)((char *)r6 + 0x20) = 45;
            }
        }
    }

    {
        s32 v = *(s32 *)((char *)r6 + 0);
        if (v > 6) goto L_end;
        switch (v) {
        case 0: goto L0;
        case 1: goto L1;
        case 2: goto L2;
        case 3: goto L3;
        case 4: goto L4;
        case 5: goto L5;
        case 6: goto L6;
        }
L0:
L1:
L2:
L3:
L4:
L5:
L6:
L_end:
        ;
    }

    return arg0;
}
