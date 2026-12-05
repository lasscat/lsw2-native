/* Converted from lsw2-cpp (func_02017bcc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

static inline s32 fxmul(s32 a, s32 b) {
    return (s32) (((s64) a * (s64) b + 0x800) >> 12);
}

void func_02017bcc(ds_ptr self_va, s32 arg1) {
    ds_ptr l;
    ds_ptr t;
    s32 dec;
    s32 has;
    (void)arg1;

    if (DS_FIELD_R(u8, self_va, 0x40) != 0 && DS_FIELD_R(u8, self_va, 0x41) != 0) {
        l = DS_FIELD_R(ds_ptr, self_va, 0x54);
        if (l != 0) {
            l -= 4;
        }
        if (l == 0) {
            DS_FIELD_W(u8, self_va, 0x40, 0);
        }
    }

    if ((DS_FIELD_R(u32, self_va, 0x8) & 0x20u) == 0x20u) {
        if (DS_FIELD_R(u8, self_va, 0x40) == 0) {
            if (DS_FIELD_R(s32, self_va, 0x64) > -0x5000) {
                ds_ptr mark   = ds_stack_mark();
                ds_ptr dec_va = ds_stack_alloc(4);
                func_02007f24(dec_va, 0.115);
                dec = DS_FIELD_R(s32, dec_va, 0);
                ds_stack_restore(mark);
                DS_FIELD_W(s32, self_va, 0x64, DS_FIELD_R(s32, self_va, 0x64) - dec);
                if (DS_FIELD_R(s32, self_va, 0x64) < -0x5000) {
                    DS_FIELD_W(s32, self_va, 0x64, -0x5000);
                }
            }
        } else {
            func_02018414(self_va + 0x64);
        }
    }

    has = 0;
    t   = DS_FIELD_R(ds_ptr, self_va, 0x2C);
    if (t != 0 && DS_FIELD_R(u8, t, 0x26) != 0) {
        has = 1;
    }
    if (has != 0) {
        func_02017ee4(self_va, t + 4, 0x4b);
        return;
    }

    if ((DS_FIELD_R(u32, self_va, 0x8) & 0x200u) == 0x200u) {
        func_02017ee4(self_va, DS_ADDR(data_020ff9b4), 0xc0);
        if (fxmul(DS_FIELD_R(s32, self_va, 0x60), DS_FIELD_R(s32, self_va, 0x60)) +
            fxmul(DS_FIELD_R(s32, self_va, 0x68), DS_FIELD_R(s32, self_va, 0x68)) < 0x40) {
            DS_FIELD_W(s32, self_va, 0x60, 0);
            DS_FIELD_W(s32, self_va, 0x68, 0);
        }
    }
}
