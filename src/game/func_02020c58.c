/* Converted from lsw2-cpp (func_02020c58) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

/* Halfword at offset 0x14e of the object; bit 1 is the flag tested here:
 * frozen ARM: ldrh [obj+0x14e]; lsl #0x1e; lsr #0x1f; cmp #1. */

void func_02020c58(ds_ptr obj, s32 a1, ...) {
    switch (DS_FIELD_R(u8, obj, 0x1bc)) {
        case 0:
            if (DS_FIELD_R(u32, obj, 0x220) == 0) {
                DS_FIELD_W(u32, obj, 0x220, 150);
            }
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 0, 1, 0);
            DS_FIELD_W(u16, obj, 0x1be, DS_FIELD_R(u32, obj, 0x220));
            DS_FIELD_W(u8, obj, 0x1bc, 1);
            break;
        case 1: {
            s16 v                        = DS_FIELD_R(s16, obj, 0x1be);
            DS_FIELD_W(u16, obj, 0x1be, v - 1);
            if (v > 0) {
                break;
            }
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
            DS_FIELD_W(u8, obj, 0x1bc, 4);
            break;
        }
        case 4:
            if ((((u32) DS_FIELD_R(u16, obj, 0x14E) << 0x1E) >> 0x1F) == 1) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x57, 0, 1, 0);
                DS_FIELD_W(u8, obj, 0x1bc, 5);
            }
            break;
        case 5:
            if ((((u32) DS_FIELD_R(u16, obj, 0x14E) << 0x1E) >> 0x1F) == 1) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x58, 0, 1, 0);
                DS_FIELD_W(u8, obj, 0x1bc, 6);
            }
            break;
        case 6:
            if ((((u32) DS_FIELD_R(u16, obj, 0x14E) << 0x1E) >> 0x1F) == 1) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 0, 1, 0);
                DS_FIELD_W(u16, obj, 0x1be, DS_FIELD_R(u32, obj, 0x220));
                DS_FIELD_W(u8, obj, 0x1bc, 1);
            }
            break;
        case 7: {
            /* Frozen ARM stores scratch halves to sp+0x4/0x6/0x8/0xa/0xc;
             * only the sp+0xc store->load (t) feeds r and the comparison. The
             * other stack scratch stores are dead and unobservable in DS memory. */
            u16 v = DS_FIELD_R(u16, obj, 0xca);
            u16 r = v + 182;
            if (v != r) {
                DS_FIELD_W(u16, obj, 0xca, r);
                DS_FIELD_W(u8, obj, 0xd0, 1);
            }
            u16 v2 = DS_FIELD_R(u16, obj, 0xca);
            DS_FIELD_W(u16, DS_FIELD_R(u32, obj, 0x24), 0x34, v2);
            break;
        }
    }
    func_02012744(obj, a1);
}
