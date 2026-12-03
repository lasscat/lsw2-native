/* Converted from lsw2-cpp (func_02060928) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad[0x700];
    u8 used[0x20];
    u8 count;
    u8 pad2[3];} Slot;

u16 func_02060928(s32 idx) {
    u16 i;
    u16 n;

    i = 0;
    n = 0x20;
    do {
        if (DS_ADDR(data_02103374)[idx].used[i] == 1) {
            i++;
        } else {
            DS_ADDR(data_02103374)[idx].used[i] = 1;
            if (i >= DS_ADDR(data_02103374)[idx].count) {
                DS_ADDR(data_02103374)[idx].count++;
            }
            return i;
        }
        n--;
    } while (n != 0);
    return i;
}
