/* Converted from lsw2-cpp (func_02023b4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02023b4c(ds_ptr arg0, ds_ptr arg1) {
    void *temp_r1;

    temp_r1 = *arg1;
    switch (DS_FIELD_R(u16, temp_r1, 0xC)) {
        case 1:
            if ((func_0204a880(temp_r1 + 0x5CE) != 0) && (DS_FIELD_R(u8, arg0, 0x1BC) != 1)) {
                DS_FIELD_W(s32, arg0, 0x21C, (s32) (DS_FIELD_R(s32, arg0, 0x21C) + 1));
            }
            break;
        case 4:
            break;
    }
}
