/* Converted from lsw2-cpp (func_0206cdbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206cdbc(ds_ptr arg0) {
    s32 temp_r1;

    temp_r1 = DS_FIELD_R(s32, arg0, 0x60);
    switch (temp_r1) {                              /* irregular */
        case 2:
            func_0206cdf4(arg0);
            DS_FIELD_W(s32, arg0, 0x60, 3);
            return;
        case 5:
            func_0206c5c0(arg0);
            return;
    }
}
