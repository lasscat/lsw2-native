/* Converted from lsw2-cpp (func_020b4018) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b4018(s32 arg0) {
    void *temp_r1;

    temp_r1 = *((s32 *) (DS_ADDR(data_0210dafc) + (arg0 * 4)));
    if (temp_r1 == NULL) {
        return;
    }
    DS_GLOBAL(ds_ptr, data_0210daf0) = temp_r1;
    if (DS_FIELD_R(u8, temp_r1, 0x25) != 2) {
        return;
    }
    func_020b4564(DS_FIELD_R(u8, temp_r1, 0x39));
    func_020b45ac(DS_FIELD_R(u8, data_0210daf0, 0x39));
    DS_FIELD_W(s32, data_0210daf0, 0x18, 0);
    DS_FIELD_W(s8, data_0210daf0, 0x25, 1);
}
