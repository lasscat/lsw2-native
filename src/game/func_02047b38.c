/* Converted from lsw2-cpp (func_02047b38) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02047b38(s32 arg0) {
    func_02047b94(arg0, 1);
    if (DS_FIELD_R(u8, arg0, 0xe) == 0) {
        DS_FIELD_W(u8, arg0, 0xd, 0);
        return;
    }
    DS_FIELD_W(u8, arg0, 0xd, 5);
    DS_VCALL(DS_FIELD_R(ds_ptr, arg0, 4), 0x24, s32(*)(ds_ptr, s32, s32, s32, s32), DS_FIELD_R(ds_ptr, arg0, 4), 4, 0, 1, 0);
}
