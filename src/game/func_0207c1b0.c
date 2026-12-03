/* Converted from lsw2-cpp (func_0207c1b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 unk_00[0xd0];
    ds_ptr unk_d0[3];
    u8 unk_dc;} Unk_0207c1b0;

void func_0207c1b0(ds_ptr arg0_va, s32 arg1) {
    Unk_0207c1b0 *arg0 = (arg0_va != 0u) ? DS_PTR(Unk_0207c1b0, arg0_va) : NULL;
    void *var_ch;
    void *var_str;
    void *var_widget;
    s32 var_r8;
    s32 var_r9;
    s32 var_r10;
    u32 var_len;
    u8 var_buf[0x44];
    u16 var_name[5];
    u32 var_flags;
    u8 *var_e;

    if (arg0->unk_dc < 3) {
        var_ch    = arg0->unk_d0[arg0->unk_dc];
        var_flags = DS_FIELD_R(u32, var_ch, 8);
        func_02060cd0(var_ch, 1, (var_flags & 0x80000000) ? 0 : 1);
    }
    func_02053c2c((s8 *) arg0 + 0x30, 0, 8, 0x20, 4, 0x100);
    if (arg1 == 3) {
        func_0207c37c((s32) arg0, 1);
    } else {
        var_ch = arg0->unk_d0[arg1];
        if (var_ch) {
            var_flags = DS_FIELD_R(u32, var_ch, 8);
            func_02060cd0(var_ch, 2, (var_flags & 0x80000000) ? 0 : 1);
        }
        if (func_02086534(DS_ADDR(data_02104d90), arg1 + 0x49)) {
            var_e       = DS_ADDR(data_02104de2) + arg1 * 6;
            var_name[0] = var_e[0];
            var_name[1] = var_e[2];
            var_name[2] = var_e[1];
            var_name[3] = var_e[3];
            var_name[4] = var_e[4];
            func_0208dd40(var_name, var_buf, 0x40);
            var_str = var_buf;
        } else {
            var_str = func_02066708(0x34);
        }
        var_widget = (s8 *) arg0 + 0x38;
        var_r8     = arg1 * 0x40 + 0x40;
        var_r9     = 0x40;
        var_len    = func_02065840(var_widget, var_str);
        if (var_len >= 0xe0) {
            var_widget = (s8 *) arg0 + 0x68;
            var_r9     = var_r9 + 5;
            var_len    = func_02065840(var_widget, var_str);
        }
        var_len = var_len >> 1;
        var_r10 = 1;
        if (var_len > 0x30) {
            switch (arg1) {
                case 0:
                    var_r8  = 0x10;
                    var_r10 = 0;
                    break;
                case 1:
                    break;
                case 2:
                    var_r8  = 0xf0;
                    var_r10 = 2;
                    break;
            }
        }
        func_0206574c(var_widget, 9, 0);
        func_02065be8(var_widget, 0x1c1, var_r8, var_r9, var_str, var_r10);
        func_0207c37c((s32) arg0, 0);
    }
    arg0->unk_dc = arg1;
}
