/* Converted from lsw2-cpp (func_0205ce64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "ds_parity.h"
#include "game_protos.h"

// The object the virtual calls return; only its field at 0x64 is used here.
typedef struct Value21092f4 {
    u8 pad00[0x64];
    u16 field64;} Value21092f4;

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Item21092f4 to DS_VCALL */

void game_input_update(ds_ptr obj) {
    if (game_input_is_disabled(obj) != 0) {
        game_input_clear_all_records(obj);
        return;
    }
    if (DS_FIELD_R(u8, obj, 0x29) >= 2) {
        s32 i;
        for (i = 0; i < 4; i++) {
            ds_ptr item_obj = DS_GLOBAL(ds_ptr, data_021092f4);
            ds_ptr item = DS_VCALL(item_obj, 0u, ds_ptr (*)(ds_ptr, s32), item_obj, i);
            game_input_update_record(obj + 10 * i, DS_FIELD_R(u16, item, 0x64));
        }
        u16 key   = DS_MMIO_R16(0x04000130u);
        u16 flags = *DS_PTR(u16, 0x027fffa8u);
        u32 value = ((key | flags) ^ 0x2fffu) & 0x2fffu;
        ds_ptr item_obj = DS_GLOBAL(ds_ptr, data_021092f4);
        ds_ptr item = DS_VCALL(item_obj, 4u, ds_ptr (*)(ds_ptr, s32), item_obj, 0x2fff);
        DS_FIELD_W(u16, item, 0x64, (u16)(value | ds_parity_buttons()));
    } else {
        u16 key   = DS_MMIO_R16(0x04000130u);
        u16 flags = *DS_PTR(u16, 0x027fffa8u);
        u16 value = (u16) (((key | flags) ^ 0x2fffu) & 0x2fffu);
        game_input_update_record(obj + 10 * DS_FIELD_R(u8, obj, 0x2a), (u16)(value | ds_parity_buttons()));
    }
}
