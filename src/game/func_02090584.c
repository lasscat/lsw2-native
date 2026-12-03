/* Converted from lsw2-cpp (func_02090584) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Manager90584 to DS_VCALL */

typedef struct Event {
    u16 field00;
    u8 field02;
    u8 field03;
    u8 field04[0x18];} Event;

void func_02090584(ds_ptr self, u16 arg1, u8 arg2) {
    if ((DS_GLOBAL(s32, data_027e02a8) & 0x40) == 0 || func_02073044() > 2) {
        if (arg1 != 0) {
            func_0206763c(DS_FIELD_R(u32, DS_FIELD_R(u32, self, 0x38c), 4) + 0x28, arg1);
        }
        if (arg2 != 0) {
            func_020675d8(DS_FIELD_R(u32, DS_FIELD_R(u32, self, 0x38c), 4) + 0x28, arg2);
        }
        return;
    }
    if (DS_GLOBAL(ds_ptr, data_021092f4)->unknown1c() != 0) {
        return;
    }
    if (arg1 == 0 && arg2 == 0) {
        return;
    }
    Event event;
    event.field00 = arg1;
    event.field02 = arg2;
    event.field03 = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a);
    func_020b04f0(DS_ADDR(data_0210794c), 0x1a, (u8 *) &event, 0xff);
}
