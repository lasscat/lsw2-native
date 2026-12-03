/* Converted from lsw2-cpp (func_0207086c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207086c(void) {
    DS_FIELD_R(ds_ptr, *DS_GLOBAL(ds_ptr, data_0210b348), 8)(DS_GLOBAL(ds_ptr, data_0210b348));
    if (DS_FIELD_R(ds_ptr, *DS_GLOBAL(ds_ptr, data_0210b348), 0x50)(DS_GLOBAL(ds_ptr, data_0210b348)) == 0) {
        do {
            DS_FIELD_R(ds_ptr, *DS_GLOBAL(ds_ptr, data_0210b348), 8)(DS_GLOBAL(ds_ptr, data_0210b348));
        } while (DS_FIELD_R(ds_ptr, *DS_GLOBAL(ds_ptr, data_0210b348), 0x50)(DS_GLOBAL(ds_ptr, data_0210b348)) == 0);
    }
    DS_GLOBAL(s32, data_027e02a8) &= ~((1 << DS_GLOBAL(s32, data_027e02a4)) | 0x40);
    func_020861bc(DS_ADDR(data_02104d90), 0xB, 0);
    if (DS_GLOBAL(s32, data_021092f4) != 0) {
        func_0205e84c();
    }
    DS_GLOBAL(s32, data_021092f4) = 0;
    func_0205ce5c(DS_ADDR(data_021027f8), 1);
}
