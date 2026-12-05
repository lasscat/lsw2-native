/* Converted from lsw2-cpp (func_0200b7fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0200b7fc(ds_ptr obj_va, ds_ptr a1, u16 a2, s32 a3, ...) {
    ds_ptr obj = (obj_va != 0u) ? obj_va : 0u;
    ds_ptr p = func_0205e80c(0x6f8, 0, 4);

    if (p != 0) {
        ds_ptr mark;
        ds_ptr buf_va;
        ds_ptr arr_va;
        ds_ptr s_va;
        s32 flag = 1;

        mark   = ds_stack_mark();
        buf_va = ds_stack_alloc(8);
        arr_va = ds_stack_alloc(12);
        s_va   = ds_stack_alloc(0x48);

        DS_FIELD_W(u16, buf_va, 0, 0);
        DS_FIELD_W(u16, buf_va, 2, a2);
        DS_FIELD_W(u16, buf_va, 4, 0);
        DS_FIELD_W(u32, arr_va, 0, 0x1000);
        DS_FIELD_W(u32, arr_va, 4, 0x1000);
        DS_FIELD_W(u32, arr_va, 8, 0x1000);
        func_020accac(s_va, a1, buf_va, arr_va);

        if ((DS_FIELD_R(u32, obj, 0x8) & 0x80000000u) != 0) {
            flag = 0;
        }
        p = func_020029c4(p, 2, DS_FIELD_R(u8, obj, 0xf3), flag, s_va);
        ds_stack_restore(mark);
    }
    func_020043f4(p);
    if ((u8) (DS_FIELD_R(u8, obj, 0xf3) + 0xa1) <= 1) {
        ds_ptr v = DS_FIELD_R(ds_ptr, p, 0x5f8);

        if (v != 0 && DS_FIELD_R(u8, v, 0xe) == 3) {
            switch (DS_FIELD_R(u8, obj, 0xf5)) {
                case 0:
                    func_020351c0(v, DS_FIELD_R(s32, obj, 0xd4), a3);
                    func_020344e0(v, 0);
                    break;
                case 1:
                    func_02034f88(v, DS_FIELD_R(u8, obj, 0xf2), 1, 1);
                    func_020344e8(v, 1);
                    break;
            }
        }
    }
    return p;
}
