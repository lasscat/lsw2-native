/* Converted from lsw2-cpp (func_0207411c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207411c(ds_ptr this_va) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr p_va = ds_stack_alloc(4);   /* Pair p at ARM sp+4 */
    u32 i;

    if (func_0205cfe8(DS_ADDR(data_021027f8), this_va + 0x70, 0, 3, 0) != 0) {
        game_audio_play_sfx(0xB6, 0);
        func_020743c4(this_va, DS_FIELD_R(s32, this_va, 0x70) & 0xFF);
        ds_stack_restore(mark);
        return;
    }
    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 1, 4) != 0) {
        game_audio_play_sfx(0xB4, 0);
        func_020742a4(this_va, DS_FIELD_R(s32, this_va, 0x70));
        ds_stack_restore(mark);
        return;
    }

    DS_FIELD_W(u16, p_va, 0, 0);
    DS_FIELD_W(u16, p_va, 2, 0);
    if (((DS_FIELD_R(u8, DS_ADDR(data_021044a4), 0) >> 2) & 1u) != 0) {
        DS_FIELD_W(u16, p_va, 0, DS_FIELD_R(u16, DS_ADDR(data_021044a4), 0x2A));
        DS_FIELD_W(u16, p_va, 2, DS_FIELD_R(u16, DS_ADDR(data_021044a4), 0x2C));
    }

    for (i = 0; i < 3; i++) {
        ds_ptr ent = this_va + 0x74 + ((u32) i * 12u);
        s32 sel = DS_FIELD_R(s32, this_va, 0x70);
        u8 flag = DS_FIELD_R(u8, ent, 0x1);

        if (func_02064a58(ent, p_va) == 0) {
            continue;
        }
        if ((sel == (s32) i && flag != 0) ||
            (s32) DS_FIELD_R(u16, ent, 0x2) >= 10) {
            game_audio_play_sfx(0xB4, 0);
            func_020742a4(this_va, DS_FIELD_R(s32, this_va, 0x70));
            ds_stack_restore(mark);
            return;
        }
        if (sel == (s32) i || flag == 0) {
            ds_stack_restore(mark);
            return;
        }
        DS_FIELD_W(s32, this_va, 0x70, (s32) i);
        game_audio_play_sfx(0xB6, 0);
        func_020743c4(this_va, DS_FIELD_R(s32, this_va, 0x70) & 0xFF);
        ds_stack_restore(mark);
        return;
    }
    ds_stack_restore(mark);
}
