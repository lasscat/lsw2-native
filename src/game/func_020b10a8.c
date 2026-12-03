/* Converted from lsw2-cpp (func_020b10a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b10a8(ds_ptr arg0) {
    func_0207281c();
    DS_FIELD_R(ds_ptr, *DS_GLOBAL(ds_ptr, data_0210b348), 0x4C)(DS_GLOBAL(ds_ptr, data_0210b348), 1);
    DS_FIELD_W(s8, arg0, 0xC, 5);
    DS_FIELD_W(s8, arg0, 6, 1);
    func_020861bc(DS_ADDR(data_02104d90), 0xB);
}
