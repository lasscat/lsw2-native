/* Converted from lsw2-cpp (func_0207281c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class GameWorld to DS_VCALL */

void func_0207281c(void) {
    DS_ADDR(data_02104344)[0] = 0;
    DS_GLOBAL(ds_ptr, data_0210b348)->unknown48(0x4e20);
    DS_GLOBAL(ds_ptr, data_0210b348)->unknown30(0x400141);
    while (DS_GLOBAL(ds_ptr, data_0210b348)->unknown00() == 0) {
        func_02072cd0();
    }
    DS_GLOBAL(ds_ptr, data_0210b348)->unknown3c();
    void *p = func_0205e80c(0x704, 3, 4);
    if (p != 0) {
        p = func_020af214(p);
    }
    DS_GLOBAL(ds_ptr, data_021092f4)                         = p;
    DS_FIELD_W(u8, DS_ADDR(data_02104d20), 0x13, 0);
    DS_FIELD_W(u16, DS_ADDR(data_02104d20), 0xc, 0);
}
