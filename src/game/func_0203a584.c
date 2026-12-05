/* Converted from lsw2-cpp (func_0203a584) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Decl-only C++ vtable classes lowered to DS_VCALL slots 0x24/0x38.
 * The original vtables remain in the ROM data. */
void func_0203a584(ds_ptr obj) {
    func_0203a6e8(obj);                               /* bl func_0203a6e8 */

    switch (DS_FIELD_R(u8, obj, 0xdu)) {              /* ldrb [r4,#0xd] */
        case 0: {
            ds_ptr sub = DS_FIELD_R(ds_ptr, obj, 0x4u);   /* ldr r0,[r4,#4] */
            ds_ptr oth = 0u;
            /* tst [sub+0x1b8],#0x100000; ldrne oth,[obj,#0x10]; cmpne oth,#0; beq .L_0203a630 */
            if ((DS_FIELD_R(u32, sub, 0x1b8u) & 0x100000u) != 0u) {
                oth = DS_FIELD_R(ds_ptr, obj, 0x10u);
            }
            if (oth != 0u) {
                /* r1=0, r2=1, r3=1, [sp,#0]=0, r1=0x1b; ldr ip,[ip,#0x24]; blx ip */
                DS_VCALL(sub, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                         sub, 0x1b, 1, 1, 0);
                DS_FIELD_W(u32, oth, 0x8u,
                           DS_FIELD_R(u32, oth, 0x8u) & ~0x200u); /* bic #0x200 */
                /* r0=oth, r1=sub; ldr r2,[oth+0,#0x38]; blx r2 */
                DS_VCALL(oth, 0x38u, void (*)(ds_ptr, ds_ptr), oth, sub);
                func_02006e88(sub, oth);              /* r0=sub, r1=oth */
                DS_FIELD_W(u8, obj, 0xdu, 1);          /* strb r0(=1),[r4,#0xd] */
            } else {
                /* .L_0203a630: r1=0 -> sub->0x6ba = 0 */
                DS_FIELD_W(u8, sub, 0x6bau, 0);
                DS_FIELD_W(u8, obj, 0xcu,
                           DS_FIELD_R(u8, obj, 0xcu) | 1u); /* orr #1 */
            }
            break;
        }
        case 1:
            break;                                    /* addeq/popeq */
        case 4: {
            ds_ptr sub = DS_FIELD_R(ds_ptr, obj, 0x4u);   /* ldr r3,[r4,#4] */
            ds_ptr oth = DS_FIELD_R(ds_ptr, obj, 0x10u);  /* ldr ip,[r4,#0x10] */
            DS_FIELD_W(u32, sub, 0x8u,
                       DS_FIELD_R(u32, sub, 0x8u) | 0x200u);
            DS_FIELD_W(u32, oth, 0x8u,
                       DS_FIELD_R(u32, oth, 0x8u) | 0x200u);
            DS_FIELD_W(u8, sub, 0x6bau, 0);           /* r1=0; strb [sub+0x6ba] */
            /* str r1(=0),[sp,#0]; r2=1,r3=1; ldr ip,[ip,#0x24]; blx ip */
            DS_VCALL(sub, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                     sub, 0, 1, 1, 0);
            DS_FIELD_W(u8, obj, 0xcu,
                       DS_FIELD_R(u8, obj, 0xcu) | 1u); /* orr #1 */
            break;
        }
    }
}
