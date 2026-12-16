/* Converted from lsw2-cpp (func_0205ef84) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class AnimObject to DS_VCALL.
 * Slots (byte offsets from frozen ARM): 0x10 (unknown10), 0x04 (unknown04),
 * 0x14 (unknown14) used twice. */

s32 game_state_update_slot_transition(ds_ptr self, s32 index, ds_ptr out_va)
{
    s32 result = 0;
    ds_ptr g = DS_ADDR(data_027e02a8);
    ds_ptr row = self + (u32)index * 32u; /* r8 + r7<<5 */
    ds_ptr obj;

    if ((DS_FIELD_R(u32, g, 0x0) & ((u32)0x10u << index)) != 0) {
        if (func_02063948(index, 0) == 3) {
            u32 mask = (u32)0x10u << index;
            DS_FIELD_W(u32, g, 0x0, DS_FIELD_R(u32, g, 0x0) & ~mask);

            if (DS_FIELD_R(u32, row, 0x48) != 0 &&
                DS_FIELD_R(u8, self + (u32)0x90u, (u32)index) == 2) {
                DS_FIELD_W(u32, g, 0x0, DS_FIELD_R(u32, g, 0x0) | ((u32)0x4u << index));
                DS_FIELD_W(u8, self + (u32)0x90u, (u32)index, 1);

                obj = DS_FIELD_R(ds_ptr, self, (u32)index * 4u);
                if (obj != 0) {
                    /* ldr r1,[obj,#0]; ldr r1,[r1,#0x10]; blx r1 */
                    DS_VCALL(obj, 0x10u, void (*)(ds_ptr), obj);

                    /* 8 word copies: obj+0x4..+0x20 -> row+0x8..+0x24 */
                    DS_FIELD_W(u32, row, 0x8, DS_FIELD_R(u32, obj, 0x4));
                    DS_FIELD_W(u32, row, 0xC, DS_FIELD_R(u32, obj, 0x8));
                    DS_FIELD_W(u32, row, 0x10, DS_FIELD_R(u32, obj, 0xC));
                    DS_FIELD_W(u32, row, 0x14, DS_FIELD_R(u32, obj, 0x10));
                    DS_FIELD_W(u32, row, 0x18, DS_FIELD_R(u32, obj, 0x14));
                    DS_FIELD_W(u32, row, 0x1C, DS_FIELD_R(u32, obj, 0x18));
                    DS_FIELD_W(u32, row, 0x20, DS_FIELD_R(u32, obj, 0x1C));
                    DS_FIELD_W(u32, row, 0x24, DS_FIELD_R(u32, obj, 0x20));

                    obj = DS_FIELD_R(ds_ptr, self, (u32)index * 4u);
                    if (obj != 0) {
                        /* ldr r1,[obj,#0]; ldr r1,[r1,#0x4]; blx r1 */
                        DS_VCALL(obj, 0x4u, void (*)(ds_ptr), obj);
                    }
                    DS_FIELD_W(ds_ptr, self, (u32)index * 4u, 0);
                    result = 1;
                }
            } else {
                obj = DS_FIELD_R(ds_ptr, self, (u32)index * 4u);
                if (obj != 0) {
                    DS_VCALL(obj, 0x14u, void (*)(ds_ptr, s32, s32, s32), obj, 8, 0, 0);
                }
            }
        }
        DS_FIELD_W(u8, out_va, 0x0, 1);
    } else {
        if (DS_FIELD_R(u32, row, 0x48) != 0) {
            if (DS_FIELD_R(u32, row, 0x64) == 0) {
                func_02063ae0(index, 0);
            }
            DS_FIELD_W(u32, g, 0x0, DS_FIELD_R(u32, g, 0x0) | ((u32)0x10u << index));
            /* strb [self+index,#0x90] = 2 */
            DS_FIELD_W(u8, self + (u32)index, 0x90, 2);

            obj = DS_FIELD_R(ds_ptr, self, (u32)index * 4u);
            if (obj != 0) {
                DS_VCALL(obj, 0x14u, void (*)(ds_ptr, s32, s32, s32), obj, 7, 0, 0);
            }
        } else {
            DS_FIELD_W(u8, out_va, 0x0, 1);
        }
    }

    return result;
}
