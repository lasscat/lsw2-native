/* Converted from lsw2-cpp (func_0207e8ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207e8ac(ds_ptr self, s32 arg1) {
    ds_ptr p = DS_ADDR(data_020eff10);
    s32 acc = 1;
    s32 k = 5;
    u32 i;

    DS_UNUSED(arg1);

    for (i = 0; i < 8u; i++) {
        s32 flag = 0;
        u32 v = DS_FIELD_R(u32, DS_ADDR(data_02104d5c), (i + 2u) * 4u);
        ds_ptr obj;
        u32 cur8;

        if (v < 100u) {
            u16 kk = (u16)k;
            k++;
            acc += (s32)func_02068e34(acc,
                                       (s32)DS_FIELD_R(s16, p, 6),
                                       (s32)DS_FIELD_R(s16, p, 8),
                                       (s32)kk,
                                       DS_FIELD_R(ds_ptr, self, 0x10),
                                       DS_ADDR(data_020ef57c) + v * 0x18u + 8u,
                                       0);
            obj = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, self, 0x14), i * 4u);
            flag = 1;
            DS_FIELD_W(u32, obj, 0x14, (DS_FIELD_R(u32, obj, 0x14) & ~0xF000u) | 0xF000u);
        }
        obj = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, self, 0x14), i * 4u);
        cur8 = DS_FIELD_R(u32, obj, 8);
        DS_FIELD_W(u32, obj, 8, flag ? (cur8 | 1u) : (cur8 & ~1u));
        p += 12u;
    }
}
