/* Converted from lsw2-cpp (func_020b90e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b90e4(u32 arg0, u8 arg1) {
    u32 var_r5;
    u8 var_r4;
    u8 temp_r0;
    u8 temp_r2;
    u16 temp_r1;

    var_r5 = arg0;
    var_r4 = arg1;
    if (DS_ADDR(data_0210db14)[0xA] & 0x20) {
        return;
    }
    if (var_r5 >= 0x1DU) {
        var_r5 = 0;
    }
    if ((var_r5 == DS_ADDR(data_0210db14)[9]) && !(DS_ADDR(data_0210db14)[0xA] & 2)) {
        return;
    }
    func_020b94e4();
    temp_r1 = *(u16 *) (DS_ADDR(data_02100a00) + var_r5 * 4);
    temp_r2 = DS_ADDR(data_02100a02)[var_r5 * 4];
    temp_r0 = DS_ADDR(data_02100a03)[var_r5 * 4];
    if (var_r4 == 0xFF) {
        var_r4 = temp_r0;
    }
    func_020b3d08(0, temp_r1, temp_r2, var_r4);
    DS_ADDR(data_0210db14)[0xA] = DS_ADDR(data_0210db14)[0xA] & ~2;
    if (!(DS_ADDR(data_0210db14)[0xA] & 1)) {
        DS_ADDR(data_0210db14)[9] = var_r5;
    }
    func_020b94fc();
}
