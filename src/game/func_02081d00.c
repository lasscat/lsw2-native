/* Converted from lsw2-cpp (func_02081d00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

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

void func_02081d00(ds_ptr arg0, s32 arg1) {
    s32 i;

    if (arg1 == arg0->f108) {
        return;
    }
    if (arg0->f108 < 6) {
        i = 0;
        do {
            if (arg0->unkC0[i] != NULL) {
                void *vt = DS_FIELD_R(ds_ptr, arg0->unkC0[i], 0);
                ((void (*)(void *)) DS_FIELD_R(ds_ptr, vt, 4))(arg0->unkC0[i]);
            }
            arg0->unkC0[i] = NULL;
            if (arg0->unk28[i] != NULL) {
                DS_FIELD_R(s32, arg0->unk28[i], 8) |= 2;
                arg0->unk28[i] = NULL;
            }
            i += 1;
        } while (i < 8);
    }
    arg0->f108 = arg1;
    arg0->f124 = 0;
    for (i = 0; i < 6; i++) {
        func_02081de4(arg0, i, (i == arg0->f108) ? 1 : 0);
    }
    for (i = 0; i < 3; i++) {
        func_02081eac(arg0, i + arg0->arr10C[arg0->f108]);
    }
    func_02082648(arg0);
}
