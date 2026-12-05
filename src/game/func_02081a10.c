/* Converted from lsw2-cpp (func_02081a10) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02081a10(ds_ptr self) {
    ds_ptr mark;
    ds_ptr buf;
    ds_ptr p2900;
    s32 f160;
    s32 sel;
    s32 idx;
    s32 i;

    f160 = DS_FIELD_R(s32, self, 0x160);
    if (f160 <= 0 || func_02062ae4((s32)(u16)(f160 - 1)) == 0u) {
        sel = -1;
    } else {
        f160 = DS_FIELD_R(s32, self, 0x160);
        sel = (s32)func_02062ae4((s32)(u16)(f160 - 1));
    }
    func_02082ef0(self, sel);

    mark = ds_stack_mark();
    buf = ds_stack_alloc(12u);
    for (i = 0; i < 6; i++) {
        u16 v = DS_FIELD_R(u16, DS_ADDR(data_020f0174), 12u + (u32)i * 2u);
        DS_FIELD_W(u16, buf, (u32)i * 2u, v);
    }

    for (i = 0; i < 5; i++) {
        u32 slot_off = 0x134u + (u32)i * 4u;
        u32 cnt_off = 0x148u + (u32)i * 4u;
        s32 cnt = DS_FIELD_R(s32, self, cnt_off);
        ds_ptr slots_i;

        if (cnt <= 0 || (i == 4 && func_02062ae4(100) < 0x3Cu)) {
            idx = -1;
        } else {
            idx = (s32)func_02062ae4((s32)(u16)(cnt - 1));
            for (;;) {
                ds_ptr arr = DS_FIELD_R(ds_ptr, self, slot_off);
                u8 elem = DS_FIELD_R(u8, arr, (u32)idx);
                if (func_0208d874((s32)elem, buf) != 0 &&
                    func_0208d8cc((u16)func_02083340(self, sel), (u16)elem) != 0u) {
                    break;
                }
                cnt = DS_FIELD_R(s32, self, cnt_off);
                idx = (s32)func_02062ae4((s32)(u16)(cnt - 1));
            }
        }
        func_02082b88(self, i, idx);
        slots_i = DS_FIELD_R(ds_ptr, self, slot_off);
        DS_FIELD_W(u16, buf, (u32)i * 2u, (u16)DS_FIELD_R(u8, slots_i, (u32)idx));
    }

    ds_stack_restore(mark);

    p2900 = DS_GLOBAL(ds_ptr, data_02102900);
    if ((p2900 != 0 ? DS_FIELD_R(s32, p2900, 4) : 0) == 9) {
        DS_FIELD_W(u8, p2900, 0x28, 1u);
    }

    for (i = 0; i < 3; i++) {
        s32 f108 = DS_FIELD_R(s32, self, 0x108);
        s32 base = DS_FIELD_R(s32, self, 0x10Cu + (u32)f108 * 4u);
        func_02081eac(self, base + i);
    }
    func_020831b0(self);
}
