/* Converted from lsw2-cpp (func_02087a54) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02087a54(ds_ptr arg0, s32 arg1, s32 arg2, ds_ptr arg3) {
    void **temp_r0;
    void **var_r0;
    void **var_r0_2;
    void **var_r0_3;

    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0xC4);
    if (temp_r0 != NULL) {
        DS_FIELD_R(ds_ptr, *temp_r0, 4)(temp_r0);
    }
    DS_FIELD_W(ds_ptr, arg0, 0xC4, NULL);
    if (DS_FIELD_R(u8, arg0, 0xC9) != 0) {
        DS_FIELD_W(u8, arg0, 0xC9, 0U);
        func_0208816c(arg0);
    }
    func_020887e0(arg0 + 0xE8);
    func_020536a8(arg0 + 0x30, 0);
    switch (arg1) {                                 /* irregular */
        case 0:
            var_r0 = func_0205e80c(0x2C, 3, 4);
            if (var_r0 != NULL) {
                var_r0 =
                    func_0206e1e8(var_r0, arg0, arg0 + 0x28, arg0 + 0x68, DS_FIELD_R(s32, arg3, 0), DS_FIELD_R(s32, arg3, 4),
                                  DS_FIELD_R(s32, arg3, 8), DS_FIELD_R(s32, arg3, 0xC), DS_FIELD_R(s32, arg3, 0x10));
            }
            DS_FIELD_W(ds_ptr, arg0, 0xC4, var_r0);
            return;
        case 1:
            if ((func_02093fa8(DS_FIELD_R(s32, arg3, 0)) == 1) || (func_02093fa8(DS_FIELD_R(s32, arg3, 0)) == 2)) {
                DS_FIELD_W(u8, arg0, 0xC8, 1U);
            }
            var_r0_2 = func_0205e80c(0x38, 3, 4);
            if (var_r0_2 != NULL) {
                var_r0_2 = func_020682c4(var_r0_2, arg0, arg0 + 0x28, arg0 + 0x68, DS_FIELD_R(s32, arg3, 0),
                                         DS_FIELD_R(s32, arg3, 4), (s32) DS_FIELD_R(u8, arg0, 0xC8));
            }
            DS_FIELD_W(ds_ptr, arg0, 0xC4, var_r0_2);
            DS_FIELD_W(u8, arg0, 0xC9, 1U);
            return;
        case 3:
            func_0208837c(arg0 + 0xE8, 0, DS_FIELD_R(u8, arg0, 0xC8));
            var_r0_3 = func_0205e80c(0x28, 3, 4);
            if (var_r0_3 != NULL) {
                var_r0_3 = func_02075d00(var_r0_3, arg0);
            }
            DS_FIELD_W(ds_ptr, arg0, 0xC4, var_r0_3);
            func_020536a8(arg0 + 0x30, 1);
            return;
    }
}
