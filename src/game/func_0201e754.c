/* Converted from lsw2-cpp (func_0201e754) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity1E754 to DS_VCALL */

ds_ptr func_0201e754(ds_ptr self, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    // Eight-byte scratch buffer the original function leaves on the stack.
    // Both words hold 0x4000 and are read back by the callee.
    ds_ptr mark;
    ds_ptr buf_va;

    mark   = ds_stack_mark();
    buf_va = ds_stack_alloc(8u);

    func_02011384(self, arg1, arg2, arg3);
    DS_FIELD_W(u32, self, 0x0, DS_ADDR(data_020fd398));
    DS_FIELD_W(u8, self, 0x216, arg4);
    DS_FIELD_W(u8, self, 0x217, 0);
    DS_FIELD_W(u8, self, 0x218, 0);
    DS_FIELD_W(u32, self, 0x21c, 0x3c);
    DS_FIELD_W(u8, self, 0x1bc, 0);
    if (DS_FIELD_R(u16, self, 0x212) != 0x19 && DS_FIELD_R(u16, self, 0x212) != 0x60) {
        DS_FIELD_W(u32, self, 0x178, 0x4000);
        DS_FIELD_W(s32, buf_va, 4, 0x4000);
        DS_FIELD_W(s32, buf_va, 0, 0x4000);
        // Slot 0x24 is called with four explicit arguments on top of `this`.
        // The last of them travels in the outgoing argument slot at [sp], and
        // the scratch buffer occupies the two stack words above it, so seven
        // words are laid out for the callee in total.
        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32, s32, s32),
                 self, 0x8a, 0, 1, 0,
                 DS_FIELD_R(s32, buf_va, 4), DS_FIELD_R(s32, buf_va, 0));
    }
    if ((u32) (arg1 - 274) <= 1) {
        DS_FIELD_R(u32, self, 0x8) &= ~0x1000000;
    }
    if (arg1 == 0x61) {
        DS_FIELD_R(u32, self, 0x8) |= 0x4000000;
    }
    switch ((s32) DS_FIELD_R(u16, self, 0xe8)) {
        case 0x107:
        case 0x10e:
        case 0x2f5:
        case 0x3c0:
        case 0x4f4:
        case 0x4fc:
        case 0x4ff:
        case 0x50a:
        case 0x511:
        case 0x577:
        case 0x773:
        case 0x788:
        case 0x791:
        case 0xa96:
        case 0x1128:
        case 0x13a4:

            DS_FIELD_W(u8, self, 0x218, 1);
            break;
    }
    ds_stack_restore(mark);
    return self;
}
