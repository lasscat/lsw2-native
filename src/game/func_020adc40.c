/* Converted from lsw2-cpp (func_020adc40) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 unk_000[0xe];
    u16 unk_00e;} Unk0210b320;

s32 func_020adc40(s32 arg0, s32 arg1) {
    WM_Disconnect(0, arg1);
    DS_GLOBAL(Unk0210b320, data_0210b320).unk_00e &= ~(1 << arg1);
    return 1;
}
