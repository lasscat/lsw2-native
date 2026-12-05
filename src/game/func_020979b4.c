/* Converted from lsw2-cpp (func_020979b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    FLAG_40 = 0x40u,
    MSG_ID_6B = 0x6B,
    NET_MSG_10 = 0x10u,
    NET_SIZE_FF = 0xFFu
};

static s16 yaw_to(ds_ptr a, ds_ptr b) {
    s32 dx = DS_FIELD_R(s32, a, 0x04) - DS_FIELD_R(s32, b, 0xB0);
    s32 dz = DS_FIELD_R(s32, a, 0x0C) - DS_FIELD_R(s32, b, 0xB8);
    return func_020985d8(dx, dz);
}

void func_020979b4(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr mark = ds_stack_mark();

    if ((DS_GLOBAL(u32, data_027e02a8) & FLAG_40) == 0u) {
        ds_ptr m = ds_stack_alloc(0x18u);
        u16 yaw;
        ds_ptr n;

        func_020370ec(m);
        DS_FIELD_W(s16, m, 0x00, MSG_ID_6B);
        DS_FIELD_W(s8, m, 0x10, 1);

        yaw = (u16)yaw_to(arg0, arg1);
        if (DS_FIELD_R(u16, arg1, 0xCA) != yaw) {
            DS_FIELD_W(u16, arg1, 0xCA, yaw);
            DS_FIELD_W(u8, arg1, 0xD0, 1u);
        }

        n = func_0205e80c(0x28u, 1u, 4);
        if (n != 0) {
            func_02037128(n, (s32)arg1, m);
        }
        func_0202c1a8((s32)(arg1 + 0x5E0u), (s32)n);

        n = func_0205e80c(0x10u, 1u, 4);
        if (n != 0) {
            func_020363f4(n, (s32)arg1, DS_FIELD_R(s8, arg0, 0x3B));
        }
        func_0202c1a8((s32)(arg1 + 0x5E0u), (s32)n);
    } else {
        ds_ptr p = ds_stack_alloc(0x1Cu);

        DS_FIELD_W(s32, p, 0x00, DS_VCALL(arg1, 0x08u, s32 (*)(ds_ptr), arg1));
        DS_FIELD_W(s16, p, 0x06, yaw_to(arg0, arg1));
        DS_FIELD_W(s8, p, 0x04, DS_FIELD_R(s8, arg0, 0x3B));
        func_020b04f0(DS_ADDR(data_0210794c), NET_MSG_10, p, NET_SIZE_FF);
    }

    ds_stack_restore(mark);
}
