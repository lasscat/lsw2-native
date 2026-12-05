/* Converted from lsw2-cpp (func_0201e3d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

/* Halfword at offset 0x14e of the object; bit 1 is the flag tested here.
 * Frozen ARM: ldrh [obj+0x14e]; lsl #0x1e; lsr #0x1f; cmp #1.
 * Written inline (no helper/macro) at each of the four test sites. */

void func_0201e3d8(ds_ptr obj, s32 a1, ...) {
    switch (DS_FIELD_R(u8, obj, 0x1bc)) {
        case 1:
            if ((((u32) DS_FIELD_R(u16, obj, 0x14E) << 0x1E) >> 0x1F) == 1) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 9, 0, 1, 0);
                DS_FIELD_W(u8, obj, 0x1bc, 2);
                DS_FIELD_W(u16, obj, 0x1be, 150);
                DS_FIELD_W(u8, obj, 0x216, 1);
            }
            break;
        case 2:
            if ((((u32) DS_FIELD_R(u16, obj, 0x14E) << 0x1E) >> 0x1F) == 1) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 0, 1, 0);
                DS_FIELD_W(u8, obj, 0x1bc, 1);
                DS_FIELD_W(u16, obj, 0x1be, 150);
                DS_FIELD_W(u8, obj, 0x216, 0);
            }
            break;
        case 3:
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x33u, 0, 1, 0);
            func_020140f8(obj);
            DS_FIELD_W(u8, obj, 0x1bc, 4);
            if (DS_FIELD_R(u16, obj, 0x212) == 134 || DS_FIELD_R(u16, obj, 0x212) == 326) {
                DS_FIELD_R(u32, obj, 0x8) &= ~1u;
            }
            break;
        case 4:
            if ((((u32) DS_FIELD_R(u16, obj, 0x14E) << 0x1E) >> 0x1F) == 1) {
                if (DS_FIELD_R(u16, obj, 0x212) == 134 || DS_FIELD_R(u16, obj, 0x212) == 326) {
                    DS_FIELD_W(u8, obj, 0x1bc, 5);
                    return;
                }
                if (DS_FIELD_R(u8, obj, 0x216) == 0) {
                    DS_FIELD_W(u8, obj, 0x1bc, 5);
                    break;
                }
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 0, 1, 0);
                DS_FIELD_W(u8, obj, 0x1bc, 1);
                DS_FIELD_W(u16, obj, 0x1be, 150);
                DS_FIELD_W(u8, obj, 0x216, 0);
            }
            break;
        case 5:
            DS_FIELD_R(u32, obj, 0x8) |= 2u;
            func_02001990(obj, 0);
            break;
    }
    func_02012744(obj, a1);
}
