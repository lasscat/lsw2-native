/* Converted from lsw2-cpp (func_0205ce64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// The object the virtual calls return; only its field at 0x64 is used here.
typedef struct Value21092f4 {
    u8 pad00[0x64];
    u16 field64;} Value21092f4;

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Item21092f4 to DS_VCALL */

void func_0205ce64(ds_ptr obj) {
    if (func_0205d058(obj) != 0) {
        func_0205cf50(obj);
        return;
    }
    if (DS_FIELD_R(u8, obj, 0x29) >= 2) {
        s32 i;
        for (i = 0; i < 4; i++) {
            Value21092f4 *item = DS_GLOBAL(ds_ptr, data_021092f4)->unknown00(i);
            func_02059e64(obj + 10 * i, DS_FIELD_R(u16, item, 0x64));
        }
        u32 value = ((DS_MMIO_R16(0x04000130u) | (*(volatile u16 *) 0x027fffa8)) ^ 0x2fff) & 0x2fff;
        DS_FIELD_W(u16, data_021092f4->unknown04(0x2fff), 0x64, value);
    } else {
        u16 value = (u16) (((DS_MMIO_R16(0x04000130u) | (*(volatile u16 *) 0x027fffa8)) ^ 0x2fff) & 0x2fff);
        func_02059e64(obj + 10 * DS_FIELD_R(u8, obj, 0x2a), value);
    }
}
