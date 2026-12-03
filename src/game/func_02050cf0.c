/* Converted from lsw2-cpp (func_02050cf0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02050cf0(ds_ptr arg0) {
    s32 sp4[3];
    u32 *dst;
    u32 *p;
    ds_ptr st;

    if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
        if (DS_FIELD_R(u8, arg0, 8) < func_02073034()) {
            st = DS_ADDR(data_02106ff3);
            if (*(st + DS_FIELD_R(u8, arg0, 8) * 64) == 0) {
                *(u16 *) (DS_ADDR(data_02106fd8) + DS_FIELD_R(u8, arg0, 8) * 64) = DS_FIELD_R(u8, arg0, 9);
                dst = (u32 *) (DS_ADDR(data_02106fb4) + DS_FIELD_R(u8, arg0, 8) * 64);
                if (dst != (u32 *) DS_ADDR(data_02106fb4)) {
                    dst[0] = *(u32 *) DS_ADDR(data_02106fb4);
                    dst[1] = *(u32 *) (DS_ADDR(data_02106d90) + 0x228);
                    dst[2] = *(u32 *) (DS_ADDR(data_02106d90) + 0x22c);
                }
                *(u32 *) (DS_ADDR(data_02106fb8) + DS_FIELD_R(u8, arg0, 8) * 64) += 0xF000;
                *(u8 *) (DS_ADDR(data_02106ff2) + DS_FIELD_R(u8, arg0, 8) * 64)  = 4;
                *(u32 *) (DS_ADDR(data_02106fcc) + DS_FIELD_R(u8, arg0, 8) * 64) = -1;
            }
            *(st + DS_FIELD_R(u8, arg0, 8) * 64) = 0;
            func_02001688(0);
            p      = (u32 *) (DS_ADDR(data_02106fb4) + DS_FIELD_R(u8, arg0, 8) * 64);
            sp4[0] = p[0];
            sp4[1] = p[1];
            sp4[2] = p[2];
            func_02091b88(DS_ADDR(data_0210930c), DS_FIELD_R(u8, arg0, 8), *(s16 *) (DS_ADDR(data_02106fd8) + DS_FIELD_R(u8, arg0, 8) * 64),
                          sp4, 1);
            func_020016c0();
        }
    }
    return 0;
}
