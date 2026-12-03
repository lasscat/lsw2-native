/* Converted from lsw2-cpp (func_0200f650) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable stays in the ROM data.
/* Lowered decl-only C++ vtable class Init to DS_VCALL */

void func_0200f650(void) {
    for (s32 i = 0; i < 2; i++) {
        u8 *block                    = (u8 *) func_0205e4f8(0x18, 3, 4);
        DS_ADDR(data_02101b1c)[DS_GLOBAL(s32, data_027e02a4)] = block;
        for (u32 j = 0; j < 2; j++) {
            *(u16 *) (DS_ADDR(data_02101b1c)[DS_GLOBAL(s32, data_027e02a4)] + j * 0xc + 4) = 0xffff;
            *(u16 *) (DS_ADDR(data_02101b1c)[DS_GLOBAL(s32, data_027e02a4)] + j * 0xc + 6) = 0xffff;
        }
        if (DS_GLOBAL(s32, data_027e02a4) == 0) {
            DS_GLOBAL(s32, data_027e02a4) = 1;
        } else {
            DS_GLOBAL(s32, data_027e02a4) = 0;
        }
    }
    func_0205d55c(DS_ADDR(data_021019f4), 0x10);
    func_0205d55c(DS_ADDR(data_02101a64), 0x10);
    func_0205d55c(DS_ADDR(data_027e0308), 0x10);
    ds_ptr obj = DS_ADDR(data_027e0308);
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32), obj, 4);
    DS_GLOBAL(s32, data_021019d8) = 0;
}
