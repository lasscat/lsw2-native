/* Converted from lsw2-cpp (func_02057cf8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable (address point data_020ff2a0)
// remains in the ROM data.
/* Lowered decl-only C++ vtable class C57CF8Object to DS_VCALL */

void func_02057cf8(ds_ptr arg0, ds_ptr obj, s32 mode, s32 flag) {
    switch (mode) {
        case 0:
            DS_VCALL(obj, 0x14u, void (*)(ds_ptr), obj);
            break;
        case 1:
            if (flag == 1) {
                DS_FIELD_R(u32, obj, 8) |= 1;
            } else {
                DS_FIELD_R(u32, obj, 8) &= 0xfffffffe;
            }
            break;
        case 2:
            func_02001990(obj, flag ? 1 : 0);
            break;
    }
}
