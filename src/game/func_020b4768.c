/* Converted from lsw2-cpp (func_020b4768) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b4768(s32 arg0, s8 arg1, s8 arg2, s8 arg3) {
    void *temp_ip;

    temp_ip = *((s32 *) (DS_ADDR(data_0210dafc) + (arg0 * 4)));
    if (temp_ip == NULL) {
        return;
    }
    DS_GLOBAL(ds_ptr, data_0210daf0) = temp_ip;
    if (arg3 != 0) {
        if (arg1 != 0xFF) {
            DS_FIELD_W(s8, temp_ip, 0x36, arg1);
        }
        DS_FIELD_W(s8, data_0210daf0, 0x37, arg2);
        DS_FIELD_W(s8, data_0210daf0, 0x38, arg3);
    } else {
        DS_FIELD_W(s8, temp_ip, 0x36, arg2);
    }
    DS_GLOBAL(ds_ptr, data_0210daf0) = NULL;
}
