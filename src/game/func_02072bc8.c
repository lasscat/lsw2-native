/* Converted from lsw2-cpp (func_02072bc8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02072bc8(void) {
    func_0209b7cc(DS_FIELD_R(s32, DS_ADDR(data_02106d90), 0xAD0));
    DS_FIELD_R(ds_ptr, *DS_GLOBAL(ds_ptr, data_0210b348), 4)(DS_GLOBAL(ds_ptr, data_0210b348));
    if (DS_FIELD_R(ds_ptr, *DS_GLOBAL(ds_ptr, data_0210b348), 0x50)(DS_GLOBAL(ds_ptr, data_0210b348)) == 0) {
        DS_FIELD_R(ds_ptr, *DS_GLOBAL(ds_ptr, data_0210b348), 8)(DS_GLOBAL(ds_ptr, data_0210b348));
        do {

        } while (DS_FIELD_R(ds_ptr, *DS_GLOBAL(ds_ptr, data_0210b348), 0x50)(DS_GLOBAL(ds_ptr, data_0210b348)) == 0);
    }
    DS_GLOBAL(s32, data_027e02a8) &= ~0x40;
    func_020861bc(DS_ADDR(data_02104d90), 0xB, 0);
    if (DS_GLOBAL(s32, data_021092f4) != 0) {
        func_0205e84c();
    }
    DS_GLOBAL(s32, data_021092f4)                         = 0;
    DS_FIELD_W(s8, DS_ADDR(data_021027f8), 0x2A, 0);
    func_0205ce5c(DS_ADDR(data_021027f8), 1);
    func_02073054(-1);
    func_020730d0(-1);
    func_0205cf50(DS_ADDR(data_021027f8));
    func_020b11b0(DS_FIELD_R(s32, DS_ADDR(data_02106d90), 0xBB8));
    func_020871f0(DS_ADDR(data_02104d90));
}
