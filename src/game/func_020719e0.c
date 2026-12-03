/* Converted from lsw2-cpp (func_020719e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class GlobalManager to DS_VCALL */

void func_020719e0(ds_ptr self) {
    DS_GLOBAL(ds_ptr, data_0210b348)->unknown30(0x400141);
    DS_GLOBAL(ds_ptr, data_0210b348)->unknown48(0x7d0);
    if (DS_GLOBAL(ds_ptr, data_0210b348)->unknown00() == 0) {
        return;
    }
    DS_GLOBAL(ds_ptr, data_0210b348)->unknown3c();
    func_0206574c(self + 0x64, 6, -2);
    func_02065600(self + 0x64, 4);
    func_02065be8(self + 0x64, 1, 0x7f, 0xc, func_02066708(0x67), 1);
    func_0206574c(self + 0x64, 0, -2);
    func_02065be8(self + 0x64, 0x61, 0x56, 0x98, func_02066708(0x69), 1);
    func_02065be8(self + 0x64, 1 + 0x100, 0xaa, 0x98, func_02066708(0x8a), 1);
    func_02065600(self + 0x64, 3);
    func_0206574c(self + 0x64, 9, -2);
    *(u8 *) (DS_ADDR(data_02104d2c) + 6)  = 0;
    *(u16 *) (DS_ADDR(data_02104d2c) + 2) = 0;
    for (;;) {
        if (func_020ad310() == 7) {
            break;
        }
        if (func_020ad310() != 9) {
            continue;
        }
        break;
    }
    if (func_020ad310() == 7) {
        *(u32 *) (self + 0xa8) = DS_GLOBAL(ds_ptr, data_0210b348)->unknown38();
    }
    *(u16 *) (self + 0xb4) = *(u16 *) (self + 0xb4) + 1;
    func_020afcbc(*(void **) (self + 0xd0), (u16) ((*(u16 *) (self + 0xb4) << 2) | 2));
    *(u32 *) (self + 0xa4) = 1;
}
