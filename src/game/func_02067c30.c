/* Converted from lsw2-cpp (func_02067c30) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02067c30(ds_ptr arg0) {
    if (func_02067d20() == 0) {
        return;
    }
    func_02053f44((s32 *) (DS_ADDR(data_02101b78) + (DS_FIELD_R(s32, arg0, 0) << 5)), 0x2000 << DS_FIELD_R(s32, arg0, 4));
}
