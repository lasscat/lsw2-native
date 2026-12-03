/* Converted from lsw2-cpp (func_02044dd4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02044dd4(ds_ptr arg0) {
    func_02029664(DS_FIELD_R(s32, arg0, 4) + 0x608, arg0 + 0x18);
    if (DS_FIELD_R(u8, arg0, 0x24) == 0) {
        return;
    }
    DS_FIELD_W(s32, arg0, 0x10, func_0202cb68(DS_FIELD_R(s32, arg0, 4) + 0x5E0));
    DS_FIELD_W(s32, arg0, 0x14, func_0202cb7c(DS_FIELD_R(s32, arg0, 4) + 0x5E0));
}
