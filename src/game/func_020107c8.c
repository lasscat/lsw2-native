/* Converted from lsw2-cpp (func_020107c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class C107C8Object to DS_VCALL */

typedef struct {
    u32 words[2];} TableEntry;

void func_020107c8(ds_ptr self, s32 value, s32 arg2, s32 arg3, u8 arg4) {
    u16 index = DS_FIELD_R(u16, self, 0x180);
    // ARM: add r0, ip, r0, lsl #0x3 -- pass entry DS address (stride 8), not a value.
    s32 res   = func_02010c0c((ds_ptr)((u32)DS_ADDR(data_020eb7b8) + ((u32)index << 3)), value);
    if (res == 0) {
        return;
    }
    DS_VCALL(self, 0x28u, void (*)(ds_ptr, s32, s32, s32, u8), self, res, arg2, arg3, arg4);
}
