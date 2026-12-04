/* Converted from lsw2-cpp (func_0205927c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205927c(s32 arg0, ds_ptr arg1) {
    ds_ptr sp;
    s32 temp_r0;
    s32 a;
    s32 b;
    s32 c;

    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 6), DS_FIELD_R(u8, arg1, 7));
    if (temp_r0 == 0) {
        return;
    }
    a = DS_FIELD_R(s16, arg1, 4) << 0xC;
    b = DS_FIELD_R(s16, arg1, 2) << 0xC;
    c = DS_FIELD_R(s16, arg1, 0) << 0xC;
    sp = ds_stack_alloc(0xC);
    DS_FIELD_W(s32, sp, 0, c);
    DS_FIELD_W(s32, sp, 4, b);
    DS_FIELD_W(s32, sp, 8, a);
    if (temp_r0 == 0) {
        return;
    }
    func_0202daac(temp_r0, DS_FIELD_R(u8, arg1, 8), DS_FIELD_R(u8, arg1, 9), (s32) sp,
                  (s32) DS_FIELD_R(u8, arg1, 0xA), (s32) DS_FIELD_R(u8, arg1, 0xB),
                  (s32) DS_FIELD_R(u8, arg1, 0xC));
}
