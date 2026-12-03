/* Converted from lsw2-cpp (func_02088014) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02088014(ds_ptr a0, u32 a1, ds_ptr a2, ds_ptr a3) {
    s32 res;
    u32 v;
    u8 *p;
    u32 *q;
    u32 *r;

    switch (a1) {
        case 0x16:
            DS_FIELD_W(u8, a0, 0xcc, 1);
            func_020b8f70(0x66, 0, 1);
            return 1;
        case 0x13:
            if (DS_FIELD_R(u8, a0, 0xca) == 0) {
                break;
            }
            v = DS_FIELD_R(u32, a2, 0);
            if (v >= 9 && v <= 0xe) {
                break;
            }
            DS_FIELD_W(u8, a0, 0xca, 0);
            r                         = DS_FIELD_R(ds_ptr, a0, 0xd0);
            v                         = DS_FIELD_R(u32, r, 8) | 1;
            DS_FIELD_W(u32, r, 8, v);
            p                         = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68);
            res                       = func_0208c77c(DS_ADDR(data_02104dc4), p[0x47a]);
            q                         = DS_FIELD_R(ds_ptr, a0, 0xd4);
            if (res != 0) {
                DS_FIELD_R(u32, q, 8) |= 1;
            } else {
                DS_FIELD_R(u32, q, 8) &= ~1;
            }
            func_02087ce4(a0, 5, 1);
            func_02087e14(a0);
            break;
        case 0x17:
            func_02087a54(a0, 0, a3, a2);
            return 1;
        case 0x18:
            func_02087a54(a0, 1, a3, a2);
            return 1;
        case 0xb:
            func_02087a54(a0, 3, a3, a2);
            break;
        case 0x1b:
            break;
        case 0x1c:
            func_020881d0();
            return 1;
        default:
            return 0;
    }
    return 0;
}
