/* Converted from lsw2-cpp (func_020bb778) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020bb778(void) {
    s32 i;
    s32 mask = 0;
    s32 tag;
    ds_ptr e;
    ds_ptr f;
    ds_ptr g;

    func_020bb74c();
    e = DS_ADDR(data_0210dd7c);
    for (i = 11; i >= 0; i--) {
        if (DS_FIELD_R(u8, e, 1) == 3) {
            f = DS_ADDR(data_0210dc20) + DS_FIELD_R(u8, e, 0) * 28;
            if (DS_FIELD_R(u8, f, 0x180) & 0x10) {
                mask |= 1 << DS_FIELD_R(u8, e, 2);
                func_020bb488(DS_FIELD_R(u8, e, 2), i | 0x20);
                DS_FIELD_W(u8, e, 1, 4);
            } else {
                func_020bb6b0(func_020bb36c(i), 0);
            }
        }
        e -= 28;
    }
    if (mask != 0) {
        SND_WaitForFreeCommand(1);
        SND_StopTimer(mask, 0, 0, 0);
        tag = SND_GetCurrentCommandTag();
        g   = DS_ADDR(data_0210dd54);
        for (i = 11; i >= 0; i--) {
            if (mask & (1 << i)) {
                DS_FIELD_W(s32, g, 0x40, tag);
            }
            g -= 28;
        }
    }
}
