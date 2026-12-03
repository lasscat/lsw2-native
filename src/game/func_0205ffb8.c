/* Converted from lsw2-cpp (func_0205ffb8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Obj5FFB8 to DS_VCALL */

void func_0205ffb8(ds_ptr self) {
    u32 buf[8];
    u32 *slot = (u32 *) (self + DS_ADDR(data_027e02a4)[0] * 4);
    u32 count = DS_FIELD_R(u32, slot, 0xd4);
    if (count == 0) {
        return;
    }
    DS_FIELD_W(u32, slot, 0xd4, 0);
    func_0205e6e0(buf, self + 0x94 + DS_ADDR(data_027e02a4)[0] * 32, count * 4);
    u32 i = 0;
    while (i < count) {
        u32 entry     = buf[i++];
        ds_ptr obj = *(ds_ptr *) (self + DS_ADDR(data_027e02a4)[0] * 4);
        u32 lo        = (u16) entry;
        entry >>= 16;
        if (DS_VCALL(obj, 0x14u, u32 (*)(ds_ptr, u32, ds_ptr, u32), obj, lo, &buf[i], entry) == 0) {
            func_0205fe58(self, lo, &buf[i], entry);
        }
        i += entry;
    }
}
