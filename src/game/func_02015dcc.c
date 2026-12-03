/* Converted from lsw2-cpp (func_02015dcc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02015dcc(ds_ptr self_va, u8 a1, u8 a2, u8 a3, u8 a4, u8 a5) {
    u8 *self = (self_va != 0u) ? DS_PTR(u8, self_va) : NULL;
    self[0x1df] = a1;
    self[0x1de] = a2;
    self[0x1d9] = a3;
    self[0x1da] = a4;
    self[0x1db] = a5;
    func_02091dc4(DS_ADDR(data_0210930c), self[0x1db], 0);
}
