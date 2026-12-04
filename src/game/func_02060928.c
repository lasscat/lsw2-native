/* Converted from lsw2-cpp (func_02060928) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u16 func_02060928(s32 idx) {
    u16 i;
    u16 n;
    u8 cnt;
    ds_ptr slot;

    slot = (ds_ptr)((u32)DS_ADDR(data_02103374) + (u32)idx * 0x724U);
    i = 0;
    n = 0x20;
    do {
        if (DS_FIELD_R(u8, slot, 0x700U + (u32)i) == 1) {
            i = (u16)(i + 1);
        } else {
            DS_FIELD_W(u8, slot, 0x700U + (u32)i, 1);
            cnt = DS_FIELD_R(u8, slot, 0x720U);
            if (i >= cnt) {
                cnt = (u8)(cnt + 1);
                DS_FIELD_W(u8, slot, 0x720U, cnt);
            }
            return i;
        }
        n = (u16)(n - 1);
    } while (n != 0);
    return i;
}
