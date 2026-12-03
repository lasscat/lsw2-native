/* Converted from lsw2-cpp (func_02063c54) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02063c54(ds_ptr arg0, s32 index, s32 arg2) {
    u8 *flags = arg0 + 0x48;
    s32 v;

    if (flags[index] == 0) {
        s32 buf[3];
        buf[0]                                    = 0;
        buf[1]                                    = 0;
        buf[2]                                    = 0;
        v                                         = func_020b9584(arg2, buf);
        *(s32 *) (arg0 + index * 4 + 0x38) = v;
        *(u8 *) (arg0 + index + 0x4c)      = *(u8 *) (arg0 + 0x60) - 1;
    }
    flags[index]++;
    return *(s32 *) (arg0 + index * 4 + 0x38);
}
