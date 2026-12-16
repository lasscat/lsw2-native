/* Converted from lsw2-cpp (func_0201ec3c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_0201ec3c(ds_ptr obj) {
    DS_FIELD_W(s8, obj, 0x1d8, DS_FIELD_R(s8, obj, 0x1d8) + 1);
    if (DS_FIELD_R(s8, obj, 0x1d8) < DS_FIELD_R(u8, obj, 0x1dc)) {
        return;
    }
    if (DS_FIELD_R(u8, obj, 0x1bc) != 0) {
        return;
    }
    DS_FIELD_W(u8, obj, 0x1bc, 1);
    game_audio_play_sfx(0xba, 0);
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
    u16 v = DS_FIELD_R(u16, obj, 0x212);
    if (v == 0x60 || v == 0x19) {
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8b, 0, 1, 0);
        DS_FIELD_W(u8, obj, 0x1bc, 4);
    }
    if (DS_FIELD_R(u16, obj, 0x212) == 0xa7) {
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8a, 0, 1, 0);
    }
}
