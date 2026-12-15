/* Converted from lsw2-cpp (func_0206468c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;} TouchFlags;

void game_touch_update(ds_ptr obj) {
    TouchFlags *f = DS_PTR(TouchFlags, obj);
    u8 c;
    s32 i;

    if (f->b6) {
        return;
    }

    if (f->b1) {
        u32 base = func_020d36c0();
        for (i = 0; i < 4; i++) {
            s32 j = (s32)(base + i) - 3;
            if (j < 0) {
                j += 5;
            }
            func_020d38bc(obj + 0x2a + 8 * i, obj + 2 + 8 * j);
        }
    } else {
        ds_ptr mark = ds_stack_mark();
        ds_ptr buf = ds_stack_alloc(8);
        do {
            TP_RequestSamplingAsync();
        } while (TP_WaitRawResult(buf) != 0);
        func_020d38bc(obj + 0x2a, buf);
        ds_stack_restore(mark);
    }

    f->b3 = f->b2;
    if (DS_FIELD_R(u16, obj, 0x30) == 0 && DS_FIELD_R(u16, obj, 0x2e) != 0) {
        c = 1;
    } else {
        c = 0;
    }
    f->b2 = c;
    if (f->b2 && !f->b3) {
        c = 1;
    } else {
        c = 0;
    }
    f->b4 = c;
    if (f->b3 && !f->b2) {
        c = 1;
    } else {
        c = 0;
    }
    f->b5 = c;
    game_touch_record_history(obj);
}
