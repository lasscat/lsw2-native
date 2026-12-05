/* Converted from lsw2-cpp (func_02038474) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Decl-only C++ vtable class Entity38474 lowered to slot-0x24 DS_VCALL.
 * The original vtable remains in the ROM data. */
void func_02038474(ds_ptr self) {
    switch (DS_FIELD_R(u8, self, 0xdu)) {             /* ldrb [r4,#0xd] */
        case 0:
            switch (DS_FIELD_R(u8, self, 0xeu)) {     /* ldrb [r4,#0xe] */
                case 0: {
                    ds_ptr ent = DS_FIELD_R(ds_ptr, self, 0x4u);
                    DS_VCALL(ent, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                             ent, 0x43, 0, 1, 0);     /* r1=0x43,r2=0,r3=1,[sp]=0 */
                    DS_FIELD_W(u32, ent, 0x194u,
                               DS_FIELD_R(u32, ent, 0x194u) & ~0x100u); /* bic #0x100 */
                    break;
                }
                case 1: {
                    ds_ptr ent = DS_FIELD_R(ds_ptr, self, 0x4u);
                    DS_VCALL(ent, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                             ent, 0x34, 0, 1, 0);     /* r1=0x34,r2=0,r3=1,[sp]=0 */
                    DS_FIELD_W(u32, ent, 0x194u,
                               DS_FIELD_R(u32, ent, 0x194u) & ~0x1000u); /* bic #0x1000 */
                    break;
                }
                /* No default: ARM's inner beq chain just falls through to
                 * .L_02038518 (the shared epilogue at 0xd). */
            }
            DS_FIELD_W(u8, self, 0xdu, 1);             /* mov r0,#1; strb [r4,#0xd] */
            break;
        case 1: {
            ds_ptr ent = DS_FIELD_R(ds_ptr, self, 0x4u);
            u16 half = DS_FIELD_R(u16, ent, 0x14eu);  /* ldrh [ent+0x100,#0x4e] */
            if ((((u32) half << 0x1eu) >> 0x1fu) != 1u) { /* lsl #30; lsr #31; cmp #1 */
                return;                               /* popne */
            }
            DS_FIELD_W(u8, ent, 0x1adu, 0);            /* strb [r1,#0x1ad]=0 */
            u8 kind = DS_FIELD_R(u8, ent, 0x6bbu);     /* ldrb [ip,#0x6bb] */
            u32 off = (u32) kind * 24u;                /* mov r0,#0x18; smulbb */
            DS_FIELD_W(u32, ent, 0x194u,
                       DS_FIELD_R(u32, ent, 0x194u) |
                       DS_FIELD_R(u32, DS_ADDR(data_020ef590), off)); /* ldr [r1,r0]; orr */
            DS_FIELD_W(u8, self, 0xcu,
                       DS_FIELD_R(u8, self, 0xcu) | 1u); /* orr #1; strb [r4,#0xc] */
            break;
        }
        /* No default: ARM's outer beq chain just pops/returns for any other
         * state value. */
    }
}
