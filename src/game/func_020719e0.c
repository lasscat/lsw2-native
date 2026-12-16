/* Converted from lsw2-cpp (func_020719e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class GlobalManager to DS_VCALL */
// ARM loads the manager ds_ptr from DS_GLOBAL(data_0210b348) and calls slots:
// 0x30 (arg 0x400141), 0x48 (arg 0x7d0), 0x00 (s32 result), 0x3c, 0x38 (s32 result).
typedef void (*GlobalManager_void1_t)(ds_ptr this_ptr, s32 arg);
typedef s32  (*GlobalManager_s32_0_t)(ds_ptr this_ptr);

void func_020719e0(ds_ptr self) {
    DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 0x30u, GlobalManager_void1_t,
             DS_GLOBAL(ds_ptr, data_0210b348), 0x400141);
    DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 0x48u, GlobalManager_void1_t,
             DS_GLOBAL(ds_ptr, data_0210b348), 0x7d0);
    if (DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 0x00u, GlobalManager_s32_0_t,
                 DS_GLOBAL(ds_ptr, data_0210b348)) == 0) {
        return;
    }
    DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 0x3cu, GlobalManager_s32_0_t,
             DS_GLOBAL(ds_ptr, data_0210b348));
    func_0206574c(self + 0x64, 6, -2);
    func_02065600(self + 0x64, 4);
    func_02065be8(self + 0x64, 1, 0x7f, 0xc, game_text_decode_string(0x67), 1);
    func_0206574c(self + 0x64, 0, -2);
    func_02065be8(self + 0x64, 0x61, 0x56, 0x98, game_text_decode_string(0x69), 1);
    func_02065be8(self + 0x64, 1 + 0x100, 0xaa, 0x98, game_text_decode_string(0x8a), 1);
    func_02065600(self + 0x64, 3);
    func_0206574c(self + 0x64, 9, -2);
    DS_FIELD_W(u8, DS_ADDR(data_02104d2c), 6, 0);
    DS_FIELD_W(u16, DS_ADDR(data_02104d2c), 2, 0);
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
        DS_FIELD_W(u32, self, 0xa8,
                   DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 0x38u, GlobalManager_s32_0_t,
                            DS_GLOBAL(ds_ptr, data_0210b348)));
    }
    DS_FIELD_W(u16, self, 0xb4, (u16) (DS_FIELD_R(u16, self, 0xb4) + 1));
    func_020afcbc(DS_FIELD_R(ds_ptr, self, 0xd0),
                  (u16) ((DS_FIELD_R(u16, self, 0xb4) << 2) | 2));
    DS_FIELD_W(u32, self, 0xa4, 1);
}
