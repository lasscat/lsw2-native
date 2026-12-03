/* Converted from lsw2-cpp (func_020ad928) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ad928(void) {
    if (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x20) != 2) {
        return 1;
    }
    func_020ad7a4(3);
    return func_020ae868();
}
