/* Converted from lsw2-cpp (func_0208ad38) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208ad38(ds_ptr arg0, s32 arg1) {
    if (arg1 == 1) {
        func_0208bf74(arg0);
        DS_FIELD_W(u8, arg0, 0x85, (u8) DS_FIELD_R(u8, DS_ADDR(data_0210930c), 0x9C));
        func_0208d478(DS_ADDR(data_021093a0), 3U);
        return;
    }
    func_0208bfec(arg0);
    func_0208d478(DS_ADDR(data_021093a0), DS_FIELD_R(u8, arg0, 0x85));
}
