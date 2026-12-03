/* Converted from lsw2-cpp (func_0204a544) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0204a544(ds_ptr arg0, ds_ptr arg1) {
    s32 temp_r0;
    u8 temp_r1;

    temp_r0 = func_0207f478(DS_FIELD_R(u8, arg0, 0xB));
    temp_r1 = DS_FIELD_R(u8, arg0, 9);
    if (temp_r1 == 4) {
        if (DS_FIELD_R(s32, arg1, 0x6AC) == 0) {
            return;
        }
        func_02007268(arg1);
        return;
    }
    func_02004b78(arg1, DS_FIELD_R(u8, (temp_r0 + (temp_r1 * 8)), 6));
}
