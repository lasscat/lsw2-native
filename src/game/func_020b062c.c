/* Converted from lsw2-cpp (func_020b062c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: only the observed vtable slots are declared.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class DispatcherTile to DS_VCALL */

// The list is a byte array of four byte entries followed by the entry count;
// the count byte is at offset 0x340.
void func_020b062c(ds_ptr unused, ds_ptr list, ds_ptr limit_va) {
    u8 *limit = (limit_va != 0u) ? DS_PTR(u8, limit_va) : NULL;
    u8 count = DS_FIELD_R(u8, list, 0x340);
    if (count >= limit[0]) {
        return;
    }
    u8 start = count;
    while (count < limit[0]) {
        u8 n    = list[count * 4];
        u32 off = count * 4;
        if (count + n > start + 0x18) {
            u8 *p   = DS_GLOBAL(ds_ptr, data_021092f4)->unknown04();
            p[0x6c] = 1;
            return;
        }
        // The two arms are the same code in the original binary; they are kept
        // separate because the compiler does not merge them here.
        if (n == 0x5c) {
            u8 *base = DS_GLOBAL(ds_ptr, data_021092f4)->unknown04();
            func_0205e6e0((s32) (base + DS_FIELD_R(u8, list, 0x340) * 4 - start * 4), (s32) (list + off),
                          (s32) (list[off] * 4));
        } else {
            u8 *base = DS_GLOBAL(ds_ptr, data_021092f4)->unknown04();
            func_0205e6e0((s32) (base + DS_FIELD_R(u8, list, 0x340) * 4 - start * 4), (s32) (list + off),
                          (s32) (list[off] * 4));
        }
        DS_FIELD_W(u8, list, 0x340, DS_FIELD_R(u8, list, 0x340) + list[count * 4]);
        count                        = DS_FIELD_R(u8, list, 0x340);
    }
}
