/* Converted from lsw2-cpp (func_02016664) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02016664(ds_ptr self_va) {
    u8 *self = (self_va != 0u) ? DS_PTR(u8, self_va) : NULL;
    u8 temp_r1;
    s32 *obj;

    func_02091dc4(DS_ADDR(data_0210930c), self[0x1db], 1);
    temp_r1 = self[0x1d9];
    if (temp_r1 != 0) {
        func_020675d8(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4) + 0x28,
                      (s32) temp_r1);
    }
    obj = func_02017800(self, 0);
    if (obj == NULL) {
        return;
    }
    ((s32(*)(s32)) DS_FIELD_R(s32, DS_FIELD_R(s32, obj, 0), 0x40))(obj);
}
