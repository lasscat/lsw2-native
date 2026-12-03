/* Converted from lsw2-cpp (func_0208cf08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208cf08(ds_ptr arg0) {
    DS_GLOBAL(s32, data_02104d90) &= ~2;
    func_0207f4c8(DS_FIELD_R(s32, DS_ADDR(data_02106d90), 0xAD8));
    func_0208cfdc();
    if (DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xAD0), 8) != 0) {
        DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xAD0), 8, 0);
    }
    if (DS_FIELD_R(s32, arg0, 8) != 0x10) {
        func_0208ac98(arg0 + 0x2C);
    }
    func_02090d58(DS_ADDR(data_0210930c));
    func_02063c18(DS_ADDR(data_02104434));
    func_020b9c64(DS_ADDR(data_0210db30));
    if (DS_FIELD_R(s32, DS_ADDR(data_02102900), 0x48) == 4) {
        return;
    }
    func_02068268(DS_ADDR(data_027e0864), 0xC9);
}
