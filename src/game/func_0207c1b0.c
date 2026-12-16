/* Converted from lsw2-cpp (func_0207c1b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 unk_00[0xd0];
    ds_ptr unk_d0[3];
    u8 unk_dc;} Unk_0207c1b0;

void func_0207c1b0(ds_ptr arg0_va, s32 arg1) {
    Unk_0207c1b0 *arg0 = DS_PTR(Unk_0207c1b0, arg0_va);
    ds_ptr mark;
    ds_ptr frame;
    ds_ptr name_va;
    ds_ptr buf_va;
    ds_ptr var_ch;
    ds_ptr var_str;
    ds_ptr var_widget;
    ds_ptr var_e;
    s32 var_r8;
    s32 var_r9;
    s32 var_r10;
    u32 var_len;
    u32 var_flags;

    /* ARM frame sp+0..+4 (stack call args), +8 (u16 name[5]), +0x12 (buf[0x40]). */
    mark = ds_stack_mark();
    frame = ds_stack_alloc(0x58);
    name_va = frame + 8;
    buf_va = frame + 0x12;

    if (arg0->unk_dc < 3) {
        var_ch = arg0->unk_d0[arg0->unk_dc];
        var_flags = DS_FIELD_R(u32, var_ch, 8);
        func_02060cd0(var_ch, 1, (var_flags & 0x80000000u) ? 0u : 1u);
    }
    DS_FIELD_W(s32, frame, 0, 4);
    DS_FIELD_W(s32, frame, 4, 0x100);
    func_02053c2c((s32)(arg0_va + 0x30), 0, 8, 0x20, 4, 0x100);

    if (arg1 == 3) {
        func_0207c37c((s32)arg0_va, 1);
    } else {
        var_ch = arg0->unk_d0[arg1];
        if (var_ch != 0) {
            var_flags = DS_FIELD_R(u32, var_ch, 8);
            func_02060cd0(var_ch, 2, (var_flags & 0x80000000u) ? 0u : 1u);
        }
        if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), arg1 + 0x49) != 0) {
            var_e = DS_ADDR(data_02104de2) + (u32)arg1 * 6;
            DS_FIELD_W(u16, name_va, 0, DS_FIELD_R(u8, var_e, 0));
            DS_FIELD_W(u16, name_va, 2, DS_FIELD_R(u8, var_e, 2));
            DS_FIELD_W(u16, name_va, 4, DS_FIELD_R(u8, var_e, 1));
            DS_FIELD_W(u16, name_va, 6, DS_FIELD_R(u8, var_e, 3));
            DS_FIELD_W(u16, name_va, 8, DS_FIELD_R(u8, var_e, 4));
            func_0208dd40(name_va, buf_va, 0x40);
            var_str = buf_va;
        } else {
            var_str = game_text_decode_string(0x34);
        }
        var_widget = arg0_va + 0x38;
        var_r8 = arg1 * 0x40 + 0x40;
        var_r9 = 0x40;
        var_len = (u32)func_02065840(var_widget, var_str);
        if (var_len >= 0xe0) {
            var_widget = arg0_va + 0x68;
            var_r9 += 5;
            var_len = (u32)func_02065840(var_widget, var_str);
        }
        var_len >>= 1;
        var_r10 = 1;
        if (var_len > 0x30) {
            switch (arg1) {
                case 0:
                    var_r8 = 0x10;
                    var_r10 = 0;
                    break;
                case 1:
                    break;
                case 2:
                    var_r8 = 0xf0;
                    var_r10 = 2;
                    break;
            }
        }
        func_0206574c(var_widget, 9, 0);
        DS_FIELD_W(s32, frame, 0, (s32)var_str);
        DS_FIELD_W(s32, frame, 4, var_r10);
        func_02065be8(var_widget, 0x1c1, var_r8, var_r9, var_str, var_r10);
        func_0207c37c((s32)arg0_va, 0);
    }
    arg0->unk_dc = (u8)arg1;
    ds_stack_restore(mark);
}
