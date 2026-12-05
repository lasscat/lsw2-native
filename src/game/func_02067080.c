/* Converted from lsw2-cpp (func_02067080) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02067080(s32 arg0, u32 arg1, u32 arg2) {
    s32 a;
    s32 b;
    s32 c;

    if (arg1 == 0xff) {
        if (arg2 <= 4) {
            return DS_FIELD_R(s32, DS_ADDR(data_02109354), (u32)arg2 << 2);
        }
    }
    if (arg1 == 0xff) {
        if (arg2 > 4) {
            if (arg2 == 5) {
                return DS_FIELD_R(s32, DS_ADDR(data_02109358),
                                  (u32)DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A) << 2);
            }
            if (arg2 == 6) {
                return func_02093d14(DS_ADDR(data_0210930c));
            }
            if (arg2 == 7) {
                return func_02093d4c(DS_ADDR(data_0210930c));
            }
        }
    }
    a = DS_FIELD_R(s32, arg0, 4);
    b = DS_FIELD_R(s32, a, 0x2C);
    c = DS_FIELD_R(s32, b, arg1 << 3);
    return DS_FIELD_R(s32, c, (arg2 - 1) << 3);
}
