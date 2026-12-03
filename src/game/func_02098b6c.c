/* Converted from lsw2-cpp (func_02098b6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02098b6c(ds_ptr arg0) {
    func_02072e54();
    if (DS_GLOBAL(ds_ptr, data_021092f4) != NULL) {
        func_02062a40(DS_FIELD_R(u16, arg0, 0x2B04));
        DS_FIELD_R(ds_ptr, *DS_GLOBAL(ds_ptr, data_021092f4), 0x18)(DS_GLOBAL(ds_ptr, data_021092f4), 1);
    }
    func_0200fa74((DS_GLOBAL(s32, data_027e02a4) * 0x38) + DS_ADDR(data_021019f4));
}
