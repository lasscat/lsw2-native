/* Converted from lsw2-cpp (func_02036e28) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interface: unknown virtuals retain their observed vtable slots.
 * r4 = [r0+0] (vtable) then [r4+0x24] -> blx r4; receiver r0 = field4. */
void func_02036e28(ds_ptr obj) {
    ds_ptr field4 = DS_FIELD_R(ds_ptr, obj, 4);
    ds_ptr ent = 0;

    /* ldrh r1,[r0+0x600,#0xb4] -> field4+0x6b4 ; literal 0xe38 -> r2.
     * func_02018210(field4, (u16)field4[0x6b4], 0xe38). */
    if (DS_FIELD_R(u16, field4, 0xc) == 1) {
        ent = field4;
        func_02018210(field4, DS_FIELD_R(u16, field4, 0x6b4), 0xe38u);
    }

    switch (DS_FIELD_R(u8, obj, 0xd)) {
        case 0:
            if (!((DS_FIELD_R(u8, field4, 0x6c3) == 0x28) ||
                  ((DS_FIELD_R(u8, field4, 0x6c4) & 4) != 0))) {
                /* tst r1,#0x2 -> r1=0xc else r1=0xd; r2=0, r3=1, [sp]=0.
                 * DS_VCALL slot 0x24 (ldr r4,[r4,#0x24] / blx r4), receiver field4. */
                if ((DS_FIELD_R(u8, field4, 0x6c4) & 2) != 0) {
                    DS_VCALL(field4, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                             field4, 0xc, 0, 1, 0);
                } else {
                    DS_VCALL(field4, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                             field4, 0xd, 0, 1, 0);
                }
                func_02004b44(field4);
                DS_FIELD_W(u8, obj, 0xd, 1);
                return;
            } else {
                DS_FIELD_W(u8, obj, 0xc, (u8)(DS_FIELD_R(u8, obj, 0xc) | 1));
                return;
            }
        case 1:
            if (ent != 0) {
                /* add r0,r4,#0xce ; add r0,r0,#0x500 => ent+0x5ce. */
                func_0204a1c4(ent + 0x5ceu);
                func_0204a400(ent + 0x5ceu, ent, 0);
                if (DS_FIELD_R(u8, ent, 0x5d7) == 7) {
                    DS_FIELD_W(u8, ent, 0x5d7, 0);
                }
                if ((func_0204a530(ent + 0x5ceu) != 0) ||
                    ((DS_FIELD_R(u16, ent, 0x5ce) & 0xf0) != 0)) {
                    /* add r1,r0,#0x100 ; ldrh [r1,#0x82] => field4+0x182. */
                    if (DS_FIELD_R(u16, field4, 0x182) == 0xc) {
                        func_02004b00(field4);
                        if (func_02037054(obj) == 0) {
                            func_02005654(field4, 0);
                        }
                    } else {
                        /* ldr r1,[r0+0x298] ; ldrh [r1,#0xae]. */
                        if (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, field4, 0x298), 0xae) != 0xd) {
                            func_02004acc(field4);
                            if (func_02037054(obj) == 0) {
                                func_02005654(field4, 1);
                            }
                        }
                    }
                    if (func_0204a530(ent + 0x5ceu) != 0) {
                        func_0204a544(ent + 0x5ceu, ent);
                    }
                    DS_FIELD_W(u8, obj, 0xc, (u8)(DS_FIELD_R(u8, obj, 0xc) | 1));
                }
            }
            break;
        default:
            return;
    }

    /* ldrh r0,[field4+0x100,#0x4e] => field4+0x14e ; lsl #30 ; lsr #31
     * extracts original bit 1; if set, obj+0xc |= 1. */
    if (((DS_FIELD_R(u16, field4, 0x14e) >> 1) & 1u) == 1u) {
        DS_FIELD_W(u8, obj, 0xc, (u8)(DS_FIELD_R(u8, obj, 0xc) | 1));
    }
}
