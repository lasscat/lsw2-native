/* Converted from lsw2-cpp (func_020983a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: only the observed vtable slot is declared.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Obj983A0 to DS_VCALL */

typedef struct Src983A0 {
    s32 pad;
    s32 f4;
    s32 f8;
    s32 fc;} Src983A0;

typedef struct Payload983A0 {
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;} Payload983A0;

void func_020983a0(ds_ptr arg0, ds_ptr arg1) {
    Payload983A0 payload;

    if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
        payload.v0 = DS_VCALL(arg1, 0x08u, s32 (*)(ds_ptr), arg1);
        payload.v1 = arg0->f4;
        payload.v2 = arg0->f8;
        payload.v3 = arg0->fc;
        func_020b04f0(DS_ADDR(data_0210794c), 0x38, &payload, 0xFF);
        return;
    }
    if (arg1 + 0x6A0 != arg0 + 4) {
        DS_FIELD_W(s32, arg1, 0x6A0, arg0->f4);
        DS_FIELD_W(s32, arg1, 0x6A4, arg0->f8);
        DS_FIELD_W(s32, arg1, 0x6A8, arg0->fc);
    }
}
