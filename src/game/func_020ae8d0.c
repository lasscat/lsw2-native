/* Converted from lsw2-cpp (func_020ae8d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020ae8d0(ds_ptr arg0) {
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0x17);
    const u16 result = DS_FIELD_R(u16, arg0, 2);
    if (result != 0) {
        func_020ad8b4(result);
        return;
    }
    func_020ad7a4(1);
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0x17);
}
