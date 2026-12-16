/* Converted from lsw2-cpp (func_020743c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020743c4(ds_ptr arg0, s32 arg1) {
    s32 val  = 1;
    s32 i    = 0;
    s32 off  = 0x38;
    ds_ptr ptr = (ds_ptr)((u32)arg0 + 0x74);
    ds_ptr stack_mark;
    ds_ptr pair;

    stack_mark = ds_stack_mark();
    pair = ds_stack_alloc(4);

    while (i < 3) {
        if (i == arg1) {
            func_0206574c((ds_ptr)((u32)arg0 + 0x40), 3, -2);
        } else {
            func_0206574c((ds_ptr)((u32)arg0 + 0x40), 0, -2);
        }
        val = func_02065be8((ds_ptr)((u32)arg0 + 0x40), val, 0x80, off,
                            game_text_decode_string(i + 3), 1);
        if (DS_FIELD_R(u8, arg0, 0xAA) == 0) {
            DS_FIELD_W(s16, pair, 0, 0x80);
            DS_FIELD_W(s16, pair, 2, (s16)off);
            func_02064b3c(ptr, pair, (ds_ptr)((u32)arg0 + 0x40), i + 3, 1);
        }
        off += 0x20;
        ptr = (ds_ptr)((u32)ptr + 0xC);
        i++;
    }
    DS_FIELD_W(u8, arg0, 0xAA, 1);
    ds_stack_restore(stack_mark);
}
