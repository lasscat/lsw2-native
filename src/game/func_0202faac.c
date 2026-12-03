/* Converted from lsw2-cpp (func_0202faac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable stays in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

typedef struct Vec3U32 {
    u32 x;
    u32 y;
    u32 z;} Vec3U32;

typedef struct Scene {
    ds_ptr vtable;
    ds_ptr entity;} Scene;

void func_0202faac(ds_ptr self) {
    Vec3U32 *dst = &DS_FIELD_R(Vec3U32, self->entity, 0x60);
    if (dst != DS_ADDR(data_020ff9b4)) {
        *dst = DS_GLOBAL(Vec3U32, data_020ff9b4);
    }
    DS_FIELD_R(s32, self->entity, 0x8) &= ~0x200;
    DS_FIELD_R(s32, self->entity, 0x8) |= 0x2000;
    DS_FIELD_W(u8, self->entity, 0x40, 0);
    if (DS_FIELD_R(u8, self->entity, 0x6bb) == 0x56) {
        self->entity->action(7, 1, 1, 0);
    }
    u32 v = DS_FIELD_R(u8, self->entity, 0x6bb);
    if (v < 0x54) {
        return;
    }
    if (v > 0x63) {
        return;
    }
    u32 kind = *(u16 *) (DS_ADDR(data_020fec72) + v * 12);
    if (kind == 0xc9) {
        return;
    }
    DS_FIELD_W(u32, self, 0x2c, (u32) func_020b95bc(kind, self->entity));
}
