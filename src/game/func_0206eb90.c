/* Converted from lsw2-cpp (func_0206eb90) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Provisional partial interface for the class whose vtable is data_020fe990.
// Observed slots: 0x00 func_0206e948, 0x04 func_0206e968, 0x08 func_0206e990,
// 0x0c func_0206ea94, 0x10 func_0206eb64, 0x14 func_0205f160.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class DsEntity to DS_VCALL */

void func_0206eb90(ds_ptr obj) {
    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 1, 4) != 0 || game_input_is_just_pressed(DS_ADDR(data_021027f8), 2, 4) != 0) {
        DS_FIELD_W(s32, obj, 0x68, 4);
        DS_VCALL(obj, 0x0cu, void (*)(ds_ptr), obj);
    }
}
