/* Converted from lsw2-cpp (func_0208aedc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208aedc(s32 arg0, s32 arg1) {
    u8 sp0[64];
    s32 temp_r4;

    if (arg1 == 0) {
        return;
    }
    temp_r4 = func_0208ad84();
    func_0206672c(arg1, sp0);
    func_0208adb8(arg0, temp_r4, sp0);
}
