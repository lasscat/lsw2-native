/* Converted from lsw2-cpp (func_020877a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020877a0(ds_ptr arg0) {
    void **temp_r0;
    void **temp_r0_2;
    void **temp_r0_3;

    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0xC4);
    if (temp_r0 != NULL) {
        DS_FIELD_R(ds_ptr, *temp_r0, 4)(temp_r0);
    }
    DS_FIELD_W(ds_ptr, arg0, 0xC4, NULL);
    temp_r0_2                       = DS_FIELD_R(ds_ptr, arg0, 0xD0);
    if (temp_r0_2 != NULL) {
        DS_FIELD_R(ds_ptr, *temp_r0_2, 4)(temp_r0_2);
    }
    DS_FIELD_W(ds_ptr, arg0, 0xD0, NULL);
    temp_r0_3                       = DS_FIELD_R(ds_ptr, arg0, 0xD4);
    if (temp_r0_3 != NULL) {
        DS_FIELD_R(ds_ptr, *temp_r0_3, 4)(temp_r0_3);
    }
    DS_FIELD_W(ds_ptr, arg0, 0xD4, NULL);
    func_02053f80(DS_ADDR(data_02101b98));
    func_0200fa74((DS_GLOBAL(s32, data_027e02a4) * 0x38) + DS_ADDR(data_021019f4));
    func_02072e54();
    func_02055c48(1);
}
