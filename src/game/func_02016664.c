/* Converted from lsw2-cpp (func_02016664) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02016664(ds_ptr self_va) {
    u8 *self = (self_va != 0u) ? DS_PTR(u8, self_va) : NULL;
    u8 temp_r1;
    s32 obj;

    func_02091dc4(DS_ADDR(data_0210930c), self[0x1db], 1);
    temp_r1 = self[0x1d9];
    if (temp_r1 != 0) {
        func_020675d8(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4) + 0x28,
                      (s32) temp_r1);
    }
    obj = func_02017800((s32) self_va, 0);
    if (obj == 0) {
        return;
    }
    /* ldr r1,[r0] / ldr r1,[r1,#0x40] / blx r1 - vtable at obj+0, slot 0x40. */
    DS_VCALL((ds_ptr) obj, 0x40u, void (*)(ds_ptr), (ds_ptr) obj);
}
