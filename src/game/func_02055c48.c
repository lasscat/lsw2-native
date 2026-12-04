/* Converted from lsw2-cpp (func_02055c48) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02055c48(s32 arg0) {
    func_020559e4(((u32)arg0 * 0x18) + DS_ADDR(data_02101dcc));
    DS_FIELD_W(u8, DS_ADDR(data_02101dbc), arg0, 0);
}
