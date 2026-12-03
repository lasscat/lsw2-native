/* Converted from lsw2-cpp (func_020325f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity325F0 to DS_VCALL */

// Table entries are 36 bytes wide.
typedef struct {
    u16 v;
    u8 pad[34];} M2C_T;

// Two byte aggregate, passed by value (the callee reads it back as a halfword).
typedef struct {
    u16 v;} HalfVal;

// Four byte aggregate, passed by value.
typedef struct {
    s32 v;} UnkVal;

void func_020325f0(ds_ptr self) {
    void *p;
    u8 flags;
    u16 v;

    flags = DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, self, 0x4), 0x6c4);
    if ((flags & 4) == 0 && (flags & 2) != 0) {
        func_02004b78((void *) DS_FIELD_R(ds_ptr, self, 0x4), 0x1d);
        DS_FIELD_W(u8, self, 0xc, DS_FIELD_R(u8, self, 0xc) | 1);
        return;
    }

    if (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, self, 0x4), 0xc) != 1) {
        DS_FIELD_W(ds_ptr, self, 0x10, (void *) func_0202cb44((void *) ((u8 *) DS_FIELD_R(ds_ptr, self, 0x4) + 0x5e0)));
        if (DS_FIELD_R(ds_ptr, self, 0x10) != 0) {
            func_02018200((void *) DS_FIELD_R(ds_ptr, self, 0x4), (s32) DS_FIELD_R(ds_ptr, self, 0x10), 0);
        }
    } else {
        HalfVal h;
        UnkVal u;
        UnkVal v2;
        h.v  = 0x2aaa;
        v2.v = 0x1e000;
        u.v  = 0x32000;
        func_0200ed14((s32) DS_FIELD_R(ds_ptr, self, 0x4), h, u, v2);
    }

    DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, self, 0x4), 0x8, DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, self, 0x4), 0x8) | 0x200);
    DS_FIELD_W(u16, DS_FIELD_R(ds_ptr, self, 0x4), 0x1a8, DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, self, 0x4), 0x1a8) | 2);
    DS_FIELD_W(u8, self, 0xd, 0);

    v = DS_ADDR(data_020f6bc2)[DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, self, 0x4), 0x6c3)].v;
    if (v & 8) {
        DS_FIELD_R(ds_ptr, self, 0x4)->action(0x2c, 0, 1, 0);
        if (DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, self, 0x4), 0x174) == 0) {
            DS_VCALL(self, 0x18u, void (*)(ds_ptr, s32, s32), self, 0xb, 5);
        }
    } else {
        DS_FIELD_W(u8, self, 0xc, DS_FIELD_R(u8, self, 0xc) | 1);
    }
}
