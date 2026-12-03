/* Converted from lsw2-cpp (func_020a4830) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020a4830(ds_ptr arg0) {
    u8 temp_r1;

    temp_r1 = DS_FIELD_R(u8, arg0, 0x23E);
    switch (temp_r1) {                              /* irregular */
        case 2:
            func_020a5234(arg0);
            return;
        case 3:
            func_020a486c(arg0);
            return;
        case 1:
            func_020a542c(arg0);
            return;
    }
}
