/* Converted from lsw2-cpp (func_020b91c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b91c8(void) {
    if (DS_FIELD_R(u8, DS_ADDR(data_0210db14), 0xA) & 0x20) {
        return;
    }
    func_020b94e4();
    func_020b4018(0);
    DS_FIELD_W(u8, DS_ADDR(data_0210db14), 0xA, (u8) (DS_FIELD_R(u8, DS_ADDR(data_0210db14), 0xA) & ~1));
    func_020b94fc();
}
