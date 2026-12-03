/* Converted from lsw2-cpp (func_02003784) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02003784(ds_ptr arg0, s32 arg1, ds_ptr arg2) {
    u16 idx = (u16)(arg1 - 0x50);
    ds_ptr str_va;
    u8 *str;
    u8 ch;
    u32 n;

    str_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ee838), (u32)idx * 0x18u);
    if (str_va != 0u) {
        str = DS_PTR(u8, str_va);
        n = func_02003948((s32)arg0, str_va);
        n = (u16)(n - 1);
        n = func_02062ae4((s32)n);
        ch = str[n];
        DS_FIELD_W(u8, arg0, 0x6c3, ch);
        func_02004404(arg0, ch);
    }

    str_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ee838), (u32)idx * 0x18u + 4u);
    if (str_va != 0u) {
        str = DS_PTR(u8, str_va);
        n = func_02003970((s32)arg0, str_va);
        if (n != 0) {
            n = (u16)(n - 1);
            n = func_02062ae4((s32)n);
            ch = str[n];
            func_020063d4(arg0, ch, arg2);
        }
    }

    str_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ee838), (u32)idx * 0x18u + 8u);
    if (str_va != 0u) {
        str = DS_PTR(u8, str_va);
        n = func_02003970((s32)arg0, str_va);
        if (n != 0) {
            n = (u16)(n - 1);
            n = func_02062ae4((s32)n);
            ch = str[n];
            func_020063d4(arg0, ch, arg2);
        }
    }

    str_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ee838), (u32)idx * 0x18u + 12u);
    if (str_va != 0u) {
        str = DS_PTR(u8, str_va);
        n = func_02003970((s32)arg0, str_va);
        if (n != 0) {
            n = (u16)(n - 1);
            n = func_02062ae4((s32)n);
            ch = str[n];
            func_020063d4(arg0, ch, arg2);
        }
    }

    str_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ee838), (u32)idx * 0x18u + 16u);
    if (str_va != 0u) {
        str = DS_PTR(u8, str_va);
        n = func_02003970((s32)arg0, str_va);
        if (n != 0) {
            n = (u16)(n - 1);
            n = func_02062ae4((s32)n);
            ch = str[n];
            func_020063d4(arg0, ch, arg2);
        }
    }

    str_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ee838), (u32)idx * 0x18u + 20u);
    if (str_va == 0u) {
        return;
    }
    str = DS_PTR(u8, str_va);
    n = func_02003970((s32)arg0, str_va);
    if (n == 0) {
        return;
    }
    {
        u32 m = func_02062ae4((s32)n);
        if (m == n) {
            return;
        }
        ch = str[m];
        func_020063d4(arg0, ch, arg2);
    }
}
