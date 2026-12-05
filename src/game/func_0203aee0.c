/* Converted from lsw2-cpp (func_0203aee0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0203aee0(ds_ptr self) {
    ds_ptr p = DS_FIELD_R(ds_ptr, self, 0x10);
    /* ARM: r0 = p; if (p != 0) r0 = p - 4; if (r0 == 0) skip the vtable check.
     * The checked word is [r0 + 0x500 + 0xce] (u16), tested against bit 0. */
    ds_ptr r = (p != 0u) ? (ds_ptr) ((u32) p - 4u) : p;

    if (r != 0u && (DS_FIELD_R(u16, (ds_ptr) ((u32) r + 0x500u), 0xceu) & 1u) != 0u) {
        return;
    }
    if (DS_FIELD_R(u8, self, 0xdu) != 1u) {
        return;
    }
    DS_FIELD_W(u8, self, 0xdu, 2u);
    DS_VCALL(DS_FIELD_R(ds_ptr, self, 0x4), 0x24u,
             void (*)(ds_ptr, u32, u32, u32, u32),
             DS_FIELD_R(ds_ptr, self, 0x4), 0x4au, 0u, 1u, 0u);
    DS_FIELD_W(u32, DS_FIELD_R(ds_ptr, self, 0x4), 0x194u, 0u);
    DS_FIELD_W(u32, DS_FIELD_R(ds_ptr, self, 0x4), 0x64u, 0u);
}
