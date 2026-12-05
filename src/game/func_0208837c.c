/* Converted from lsw2-cpp (func_0208837c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208837c(ds_ptr s_va, s32 a, s32 b) {
    ds_ptr mark, frame, out, pair, bytes;
    s32 i;

    mark  = ds_stack_mark();
    frame = ds_stack_alloc(0x48);

    if (DS_FIELD_R(u16, s_va, 6) != (u16)a) {
        func_02088574(s_va);
        if (a == 3) {
            pair  = frame + 0x3c;
            bytes = frame + 0x38;
            out   = frame + 0x40;
            DS_FIELD_W(s16, pair, 0, 9);
            DS_FIELD_W(s16, pair, 2, 4);
            DS_FIELD_W(u8, bytes, 0, 9);
            DS_FIELD_W(u8, bytes, 1, 4);
            DS_FIELD_W(u8, bytes, 2, 0xe);
            DS_FIELD_W(u8, bytes, 3, 0xd);
            func_02054c80(out, DS_FIELD_R(u32, s_va, 0), 0x5a0 - 0xd, 0xd,
                          DS_FIELD_R(u16, s_va, 4), 0, 0, 0, pair, (s32)0x0d0e0409u);
        } else if (a == 0) {
            pair  = frame + 0x2c;
            bytes = frame + 0x28;
            out   = frame + 0x30;
            DS_FIELD_W(s16, pair, 0, 9);
            DS_FIELD_W(s16, pair, 2, 4);
            DS_FIELD_W(u8, bytes, 0, 0);
            DS_FIELD_W(u8, bytes, 1, 0x18);
            DS_FIELD_W(u8, bytes, 2, 0xe);
            DS_FIELD_W(u8, bytes, 3, 0xd);
            func_02054c80(out, DS_FIELD_R(u32, s_va, 0), 0x5a0 - 0xd, 0xd,
                          DS_FIELD_R(u16, s_va, 4), 0, 0, 0, pair, (s32)0x0d0e1800u);
        } else if (a == 2) {
            pair  = frame + 0x1c;
            bytes = frame + 0x18;
            out   = frame + 0x20;
            DS_FIELD_W(s16, pair, 0, 2);
            DS_FIELD_W(s16, pair, 2, 7);
            DS_FIELD_W(u8, bytes, 0, 0);
            DS_FIELD_W(u8, bytes, 1, 0x2f);
            DS_FIELD_W(u8, bytes, 2, 0x1c);
            DS_FIELD_W(u8, bytes, 3, 8);
            func_02054c80(out, DS_FIELD_R(u32, s_va, 0), 0x5a0 - 0xd, 0xd,
                          DS_FIELD_R(u16, s_va, 4), 0, 0, 0, pair, (s32)0x081c2f00u);
        }
        if (b != 0) {
            DS_FIELD_W(u8, s_va, 0xf, 3);
            DS_FIELD_W(u8, s_va, 0x10, 4);
        }
        for (i = 0; i < 3; i++) {
            s32 sel = (DS_FIELD_R(u16, s_va, 0xa) == i) ? 1 : 0;
            func_020885a4(s_va, i, DS_FIELD_R(u8, s_va, 0xe + i), sel);
        }
        DS_FIELD_W(u16, s_va, 6, (u16)a);
        DS_FIELD_W(u8, s_va, 0x14, (u8)b);
        DS_FIELD_W(u16, s_va, 8, 4);
    }
    DS_FIELD_W(u16, s_va, 0xa, 3);
    ds_stack_restore(mark);
}
