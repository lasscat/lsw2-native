/* Converted from lsw2-cpp (func_0205df94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205df94(ds_ptr arg0) {
    s32 i = 0;
    u32 z = 0;
    if ((s32) DS_FIELD_R(u8, arg0, 0x22) > 0) {
        do {
            if (((s32 *) arg0)[i + 1] != 0) {
                func_0205e860(((s32 *) arg0)[i + 1]);
            }
            ((s32 *) arg0)[i + 1] = z;
            i += 1;
        } while (i < (s32) DS_FIELD_R(u8, arg0, 0x22));
    }
    func_0205dfe8(arg0);
}
