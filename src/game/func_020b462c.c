/* Converted from lsw2-cpp (func_020b462c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b462c(s32 arg0) {
    void *temp_r0;

    temp_r0 = *((s32 *) (DS_ADDR(data_0210dafc) + (arg0 * 4)));
    if (temp_r0 == NULL) {
        return;
    }
    DS_GLOBAL(ds_ptr, data_0210daf0) = temp_r0;
    if (DS_FIELD_R(u8, temp_r0, 0x25) != 1) {
        return;
    }
    if (DS_FIELD_R(u32, temp_r0, 0x18) == 0 || SND_IsFinishedCommandTag(DS_FIELD_R(u32, temp_r0, 0x18)) != 0) {
        func_020b8688();
    }
    if (((u8 *) DS_GLOBAL(ds_ptr, data_0210daf0))[0x35]-- == 0) {
        ((u8 *) DS_GLOBAL(ds_ptr, data_0210daf0))[0x35] = 0;
        ((u8 *) DS_GLOBAL(ds_ptr, data_0210daf0))[0x27]--;
        if (((u8 *) DS_GLOBAL(ds_ptr, data_0210daf0))[0x27] == 0) {
            ((u8 *) DS_GLOBAL(ds_ptr, data_0210daf0))[0x27] = ((u8 *) DS_GLOBAL(ds_ptr, data_0210daf0))[0x2c];
            if (((u8 *) DS_GLOBAL(ds_ptr, data_0210daf0))[0x34]-- == 0) {
                ((u8 *) DS_GLOBAL(ds_ptr, data_0210daf0))[0x34] = 0;
                if (DS_FIELD_R(u16, data_0210daf0, 0x1e)-- == 0) {
                    if (func_020b5bd4() == 1) {
                        return;
                    }
                    DS_FIELD_R(u16, data_0210daf0, 0x1e)--;
                }
                func_020b5d3c();
            }
            if (((u8 *) DS_GLOBAL(ds_ptr, data_0210daf0))[0x2d] & 0x10) {
                ;
            } else {
                func_020b73e0();
            }
        } else {
            func_020b73e0();
        }
    } else {
        func_020b73e0();
    }
    func_020b8a90();
    func_020b7dc4();
    DS_FIELD_W(u32, data_0210daf0, 0x18, SND_GetCurrentCommandTag());
}
