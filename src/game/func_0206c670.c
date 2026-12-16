/* Converted from lsw2-cpp (func_0206c670) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Byte offsets from the ARM half/word accesses (r4 = c, r1/r0 = c + 0x800). */
#define CTX_IDX    0x54u
#define CTX_STATE  0x60u
#define ENT_STRIDE 0x20u   /* lsl #5 */
#define ENT_OBJ    0x0u
#define ENT_V18    0x18u
#define ENT_V1A    0x1au
#define FLAGS_OFF  0x880u
#define CTX_CNT    0x882u
#define CTX_MODE   0x884u
#define CTX_SEL    0x886u
#define CTX_V88C   0x88cu
#define CTX_V88E   0x88eu
#define CTX_V890   0x890u

typedef enum Index {
    INDEX_0,
    INDEX_1
} Index;

void game_dialog_update(ds_ptr c) {
    s32 idx;
    s32 which;
    s32 ret;
    ds_ptr ent;
    ds_ptr obj;
    ds_ptr v1a;
    u16 flags;

    switch (DS_FIELD_R(s32, c, CTX_STATE)) {
        case 3:
            flags = DS_FIELD_R(u16, c, FLAGS_OFF);
            if ((flags & (1u << 4)) == 0) {
                ret = func_0206cf14(c, 6);
                flags = (u16)((flags & (u16)~(1u << 4)) | ((u16)(ret & 1) << 4));
                DS_FIELD_W(u16, c, FLAGS_OFF, flags);
                return;
            }
            if (DS_FIELD_R(u16, c, CTX_MODE) < 3) {
                func_0206c8e8(c);
                return;
            }
            if (DS_FIELD_R(u16, c, CTX_MODE) == 5) {
                return;
            }
            DS_FIELD_W(u16, c, CTX_CNT, (u16)(DS_FIELD_R(u16, c, CTX_CNT) - 1u));
            if (DS_FIELD_R(u16, c, CTX_CNT) == 0) {
                DS_FIELD_W(s32, c, CTX_STATE, 4);
            }
            return;

        case 4:
            if (func_0206cf9c(c, 6) == 0) {
                return;
            }
            DS_FIELD_W(s32, c, CTX_STATE, 5);
            func_020536a8(c + CTX_IDX, 0);
            func_020536ec(c + CTX_IDX, c + 0x44u);
            func_0206ced8(c);
            return;

        case 7:
            idx = DS_FIELD_R(s32, c, CTX_IDX);
            ent = c + (u32)idx * ENT_STRIDE;
            if (DS_FIELD_R(u16, ent, ENT_V18) != 0) {
                func_020675d8(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4) + 0x28,
                              DS_FIELD_R(u16, ent, ENT_V18));
            }
            if (DS_FIELD_R(u16, c, CTX_MODE) <= 2) {
                v1a = ent + ENT_V1A + (u32)DS_FIELD_R(u16, c, CTX_SEL) * 2u;
                if (DS_FIELD_R(u16, v1a, 0) != 0) {
                    func_020675d8(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4) + 0x28,
                                  DS_FIELD_R(u16, v1a, 0));
                }
            }
            /* fall through to case 6 (ARM .L_0206c790) */

        case 6:
            func_020536a8(c + CTX_IDX,
                          (DS_FIELD_R(u16, c, FLAGS_OFF) & (1u << 3)) != 0 ? 1 : 0);
            idx = DS_FIELD_R(s32, c, CTX_IDX);
            obj = DS_FIELD_R(ds_ptr, c + (u32)idx * ENT_STRIDE, ENT_OBJ);
            if (obj != 0) {
                which = -1;
                if (DS_FIELD_R(u16, c, CTX_MODE) < 3) {
                    which = DS_FIELD_R(u16, c, CTX_SEL);
                }
                DS_VCALL(obj, 0x0u, void (*)(ds_ptr, s32, s32), obj, 0, which);
            }
            if (DS_FIELD_R(u16, c, CTX_MODE) != 4 &&
                (DS_FIELD_R(u16, c, FLAGS_OFF) & (1u << 9)) == 0) {
                func_0206d00c(c, 0);
            }
            DS_FIELD_W(s32, c, CTX_STATE, 0);
            return;

        case 1:
            if ((DS_GLOBAL(s32, data_027e02a8) & 0x30) != 0) {
                return;
            }
            if ((DS_GLOBAL(s32, data_027e02a8) & 0x3) != 0) {
                return;
            }
            /* Entry slot 0/1. func_0206b934 indexes ent[] with it and saves it in
             * flags.b10 when it defers to state 1. The enum-typed if/else keeps the
             * moveq #0 / movne #1 order. */
            {
                Index index;
                if ((DS_FIELD_R(u16, c, FLAGS_OFF) & (1u << 10)) == 0) {
                    index = INDEX_0;
                } else {
                    index = INDEX_1;
                }
                func_0206b934(c, index,
                              DS_FIELD_R(u16, c, CTX_V88C),
                              DS_FIELD_R(u16, c, CTX_V88E),
                              DS_FIELD_R(u16, c, CTX_MODE),
                              DS_FIELD_R(u16, c, CTX_V890));
            }
            return;

        case -1:
        case 0:
        case 2:
        case 5:
            return;
    }
}
