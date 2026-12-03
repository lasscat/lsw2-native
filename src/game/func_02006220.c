/* Converted from lsw2-cpp (func_02006220) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02006220(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr row;
    u32 i;

    row = DS_ADDR(data_020eebb8) + 5u * DS_FIELD_R(u8, arg0, 0x6bb);
    for (i = 0; i < 5; i++) {
        u8 b = DS_FIELD_R(u8, row, i);

        if (b != 0xFA) {
            func_020063d4(arg0, b, arg1);
        } else {
            DS_FIELD_W(u16, arg0, 0x6e8u + 2u * i, 0xFA);
            if (i == 4) {
                DS_FIELD_W(u8, arg0, 0x1df, 0);
                DS_FIELD_W(u8, arg0, 0x207, 0);
            }
        }
    }
    u32 row_index = DS_FIELD_R(u8, arg0, 0x6bb);
    u8 value = DS_FIELD_R(u8, DS_ADDR(data_020ef581), 24u * row_index);
    DS_FIELD_W(u8, arg0, 0x6c3, value);
    func_02004404(arg0, value);
}
