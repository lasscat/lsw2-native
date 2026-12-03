/* Converted from lsw2-cpp (func_020adbcc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020adbcc(s32 arg0, s32 arg1, s32 arg2, s8 arg3) {
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x44, arg1);
    DS_FIELD_W(s8, DS_ADDR(data_0210b320), 0, arg3);
    func_020ad7a4(3);
    if ((arg1 == 1) || (arg1 == 3) || (arg1 == 5)) {
        MI_CpuCopy8(arg2, DS_ADDR(data_0210b460), 0xC0);
        DC_FlushRange(DS_ADDR(data_0210b460), 0xC0);
        return func_020ae910();
    }
    func_020ad528(DS_ADDR(data_02100014), arg1);
    return 1;
}
