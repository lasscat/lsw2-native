/* Converted from lsw2-cpp (func_02098308) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02098308(ds_ptr arg0, s32 arg1) {
    if (arg1 != DS_FIELD_R(s32, DS_ADDR(data_02109358), (DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A) * 4))) {
        return;
    }
    func_020b3b38(DS_ADDR(data_027e0bd0), DS_FIELD_R(u8, arg0, 0x3B), DS_FIELD_R(u8, arg0, 0x3C));
}
