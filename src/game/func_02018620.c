/* Converted from lsw2-cpp (func_02018620) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02018620(ds_ptr arg0) {
    DS_FIELD_W(u16, arg0, 4, (u16) (DS_FIELD_R(u16, arg0, 4) - 1));
    if (DS_FIELD_R(u16, arg0, 4) != 0) {
        return;
    }
    if (arg0 == NULL) {
        return;
    }
    func_020185b4(arg0);
    func_0205e84c(arg0);
}
