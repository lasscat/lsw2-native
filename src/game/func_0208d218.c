/* Converted from lsw2-cpp (func_0208d218) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208d218(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0x38) != 0) {
        func_0208d244(arg0);
    }
    DS_FIELD_W(u8, arg0, 0x38, 1U);
    DS_FIELD_W(s8, arg0, 0x39, 0);
}
