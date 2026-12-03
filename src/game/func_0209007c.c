/* Converted from lsw2-cpp (func_0209007c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtables remain in the ROM data.
/* Lowered decl-only C++ vtable class Object9007c to DS_VCALL */

// The two global objects of this type; they stay in the ROM bss.
void func_0209007c(ds_ptr self, ds_ptr event, u8 arg) {
    DS_FIELD_W(u8, event, 0xe, arg);
    // The mask is built before the flag word is read; that order is what makes
    // mwccarm keep the event pointer live in r1 across the test.
    if (((1 << arg) & DS_FIELD_R(u32, self, 0x3cc)) != 0) {
        return;
    }
    ((ds_ptr) (self + 0x390))->unknown08(event);
    if ((DS_FIELD_R(u32, event, 0x8) & 4) == 4) {
        ((ds_ptr) DS_ADDR(data_02101a64)[0])->unknown0c(event);
    }
    ((ds_ptr) DS_ADDR(data_021019f4)[0])->unknown0c(event);
}
