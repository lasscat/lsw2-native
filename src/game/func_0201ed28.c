/* Converted from lsw2-cpp (func_0201ed28) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// One-word value object passed by value to the sub-object setter.
typedef struct Amount {
    int value;} Amount;

void func_0201ed28(ds_ptr obj, s32 arg) {
    if (arg == 4) {
        DS_FIELD_W(u8, obj, 0x1bc, 4);
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
        u8 *p = DS_FIELD_R(ds_ptr, obj, 0x148);
        u32 v = (p != 0) ? (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, p, 8), 4) << 12) : 0;
        Amount amount;
        amount.value = (int) (v - 0x1000);
        func_0209f948((void *) (obj + 0xd4), amount);
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x58, 0, 1, 0);
        if (DS_FIELD_R(u8, obj, 0x218) == 0) {
            return;
        }
        DS_FIELD_R(u32, obj, 0x8) &= ~1;
        DS_FIELD_R(u32, obj, 0x8) &= ~0x200000;
    } else {
        DS_FIELD_W(u8, obj, 0x1bc, 0);
    }
}
