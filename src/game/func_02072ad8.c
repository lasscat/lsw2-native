/* Converted from lsw2-cpp (func_02072ad8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
//
// This is the manager object stored in DS_GLOBAL(ds_ptr, data_0210b348).  The same global is
// declared with other partial views in other translation units
// (src/auto/func_0207281c.cpp: "GameWorld", src/auto/func_020719e0.cpp:
// "GlobalManager", ...); a shared header needs coordinator design.
/* Lowered decl-only C++ vtable class Manager72AD8 to DS_VCALL */

// The object the virtual calls return; only its field at 0x64 is used by
// func_0205ce64.
typedef struct Value {
    u8 pad00[0x64];
    u16 field64;} Value;

// The object stored in DS_GLOBAL(ds_ptr, data_021092f4) is created here; its interface is
// declaration only, the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Item72AD8 to DS_VCALL */

void func_02072ad8(void) {
    DS_ADDR(data_02104344)[0] = 0;
    DS_GLOBAL(ds_ptr, data_0210b348)->unknown48(0x4e20);
    DS_GLOBAL(ds_ptr, data_0210b348)->unknown30(0x00400141);
    if (DS_GLOBAL(ds_ptr, data_0210b348)->unknown00() == 0) {
        do {
            func_02072cd0();
        } while (DS_GLOBAL(ds_ptr, data_0210b348)->unknown00() == 0);
    }
    ds_ptr scene = (ds_ptr)func_0205e80c(0x704, 3, 4);
    if (scene != 0) {
        scene = (ds_ptr) func_020af214(scene);
    }
    DS_GLOBAL(ds_ptr, data_021092f4) = scene;
    DS_GLOBAL(ds_ptr, data_0210b348)->unknown40(DS_ADDR(data_020ee000), 0);
    DS_FIELD_W(u8, DS_ADDR(data_02104d20), 0x13, 0);
    DS_FIELD_W(u16, DS_ADDR(data_02104d20), 0xc, 0);
}
