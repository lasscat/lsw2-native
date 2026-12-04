/* Converted from lsw2-cpp (func_020ae910) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ae910(void) {
    s32 st;
    s32 t;
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0x22);
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x30, 0);
    st                                     = DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x20);
    if ((st != 4) && (st != 6) && (st != 5)) {
        goto big;
    }
    func_020ad528(DS_ADDR(data_0210022c));
    return 1;
big:
    t = WM_StartConnectEx(DS_ADDR(func_020ae9c8), DS_ADDR(data_0210b460), 0, 1, 0);
    if (t == 0) {
        return 1;
    }
    if (t != 2) {
        func_020ad8b4(t);
        return 0;
    }
    if (func_020addf0(0x23) != 0) {
        func_020ad528(DS_ADDR(data_02100258));
        return 1;
    }
    func_020ad528(DS_ADDR(data_02100270));
    return 0;
}
