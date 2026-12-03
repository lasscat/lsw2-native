/* Converted from lsw2-cpp (func_020560fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020560fc(s32 arg0, ds_ptr arg1) {
    u16 sp2;
    volatile u16 sp0;
    void *temp_r0;

    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    if (temp_r0 == NULL) {
        return;
    }
    func_02098440(&sp2, DS_FIELD_R(u8, arg1, 2));
    sp0 = sp2;
    if (DS_FIELD_R(u16, temp_r0, 0xCA) != sp2) {
        DS_FIELD_W(u16, temp_r0, 0xCA, sp2);
        DS_FIELD_W(s8, temp_r0, 0xD0, 1);
    }
}
