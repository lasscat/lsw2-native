/* Converted from lsw2-cpp (func_020acb18) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020acb18(ds_ptr arg0, s32 arg1) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ffc24));
    func_020aaf08(arg0 + 4);
    DS_FIELD_W(s8, arg0, 0x1C, 0);
    DS_FIELD_W(s8, arg0, 0x1D, 0);
    func_020acbc4(arg0, arg1);
    return arg0;
}
