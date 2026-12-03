/* Converted from lsw2-cpp (func_020473a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Result of the virtual call at slot 0x3c.  The non-trivial copy constructor
// makes the compiler return this class type through an invisible reference
// (the caller passes the destination in r0).
class LookupResult {
public:
    s32 value;
    LookupResult(const LookupResult &other);
};

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only, so the original vtable stays in the ROM data.
/* Lowered decl-only C++ vtable class Entity473A8 to DS_VCALL */

// Pair table; the const qualification keeps the compiler from reordering the
// two lookups.
void func_020473a8(ds_ptr obj, s32 arg1) {
    ds_ptr ent = DS_FIELD_R(ds_ptr, obj, 4);
    DS_FIELD_R(u32, ent, 0x8) &= ~0x200;
    if (arg1 != 0) {
        s32 value;
        func_02007f24(&value, 0x33333333, 0x3FE33333);
        if (DS_FIELD_R(s32, ent, 0x64) >= value) {
            return;
        }
        if (DS_FIELD_R(u8, obj, 0x16) == 0x16) {
            return;
        }
        if (DS_FIELD_R(u8, obj, 0x16) == 0x17) {
            return;
        }
        s32 value2;
        func_02007f24(&value2, 0x33333333, 0x3FE33333);
        DS_FIELD_W(s32, ent, 0x64, value2);
        return;
    }
    s32 scale;
    if ((u32) ((DS_FIELD_R(u8, obj, 0x16) + 0xea) & 0xff) <= 1) {
        s64 sum = (s64) DS_FIELD_R(s32, ent, 0x60) * DS_FIELD_R(s32, ent, 0x60) +
                  (s64) DS_FIELD_R(s32, ent, 0x68) * DS_FIELD_R(s32, ent, 0x68);
        DS_MMIO_W16(0x040002b0u, 1);
        DS_MMIO_W32(0x040002b8u, (u32) sum * 4);
        DS_MMIO_W32(0x040002bcu, (u32) ((sum * 4) >> 32));
        while (DS_MMIO_R16(0x040002b0u) & 0x8000) {
        }
        s32 count = DS_MMIO_R32(0x040002b4u);
        s32 half  = (count + 1) >> 1;
        s32 unit;
        func_02007f24(&unit, 0x9999999a, 0x3fe99999);
        scale = (s32) (((s64) half * unit + 0x800) >> 12);
    } else {
        LookupResult result = DS_VCALL(ent, 0x3cu, s32 (*)(ds_ptr, u32), ent, 0xf5);
        scale               = result.value;
    }
    s16 ax                      = DS_ADDR(data_020f88c4)[(DS_FIELD_R(u16, ent, 0xca) >> 4) * 2];
    s16 ay                      = DS_ADDR(data_020f88c4)[(DS_FIELD_R(u16, ent, 0xca) >> 4) * 2 + 1];
    DS_FIELD_W(s32, ent, 0x60, (s32) (((s64) scale * ax + 0x800) >> 12));
    DS_FIELD_W(s32, ent, 0x68, (s32) (((s64) scale * ay + 0x800) >> 12));
}
