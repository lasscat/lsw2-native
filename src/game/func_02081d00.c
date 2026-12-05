/* Converted from lsw2-cpp (func_02081d00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Frozen 32-bit layout of the object at arg0. Array fields hold ds_ptr values
 * and keep their natural 4-byte stride (ARM: add rX, r7, rI, lsl #2). */
typedef struct {
    u8 pad0[0x28];
    ds_ptr unk28[8];
    u8 pad48[0xC0 - 0x48];
    ds_ptr unkC0[8];
    u8 padE0[0x108 - 0xE0];
    s32 f108;
    s32 arr10C[3];
    u8 pad118[0x124 - 0x118];
    s32 f124;} S;

typedef void (*VCallFn)(ds_ptr);

void func_02081d00(ds_ptr arg0, s32 arg1) {
    S *s = DS_PTR(S, arg0);
    s32 i;

    if (arg1 == s->f108) {
        return;
    }
    if (s->f108 < 6) {
        i = 0;
        do {
            ds_ptr obj = s->unkC0[i];
            if (obj != 0u) {
                DS_VCALL(obj, 4u, VCallFn, obj); /* ldr [obj] / ldr [vt,#4] / blx */
            }
            s->unkC0[i] = 0u;
            obj = s->unk28[i];
            if (obj != 0u) {
                DS_FIELD_W(s32, obj, 8, DS_FIELD_R(s32, obj, 8) | 2);
                s->unk28[i] = 0u;
            }
            i += 1;
        } while (i < 8);
    }
    s->f108 = arg1;
    s->f124 = 0;
    for (i = 0; i < 6; i++) {
        func_02081de4(arg0, i, (i == s->f108) ? 1 : 0);
    }
    for (i = 0; i < 3; i++) {
        func_02081eac(arg0, i + s->arr10C[s->f108]);
    }
    func_02082648(arg0);
}
