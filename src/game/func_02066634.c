/* Converted from lsw2-cpp (func_02066634) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad[8];
    u8 language : 7;
    u8 loaded : 1;} Settings;

void func_02066634(s32 arg0) {
    u8 info[0x50];
    s32 cur;

    if (!DS_GLOBAL(Settings, data_02104364).loaded) {
        OS_GetOwnerInfo(info);
        arg0                   = DS_ADDR(data_020edda0)[info[0]];
        DS_GLOBAL(Settings, data_02104364).language = arg0;
        DS_GLOBAL(Settings, data_02104364).loaded   = 1;
    }
    if (arg0 >= 1) {
        arg0 = 0;
    }
    cur = DS_ADDR(data_02104914)[0];
    if (cur != arg0) {
        if (cur != 1) {
            func_0205ab6c(DS_ADDR(data_020edca0)[cur]);
        }
        func_0205ab1c(DS_ADDR(data_020edca0)[arg0]);
        func_0205ccf8();
        DS_ADDR(data_02104914)[0] = arg0;
    }
    DS_ADDR(data_02104914)[1] = 0x2c;
}
