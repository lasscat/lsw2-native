/* Converted from lsw2-cpp (func_02017e8c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
struct Out;

/* Lowered decl-only C++ vtable class Sub to DS_VCALL */

typedef struct Obj {
    u8 pad00[0x20];
    ds_ptr sub;
    u8 pad24[0x8c];
    s32 s0;
    s32 s1;
    s32 s2;} Obj;

typedef struct Out {
    s32 w0;
    s32 w1;
    s32 w2;
    s32 w3;
    s32 w4;
    s32 w5;} Out;

void func_02017e8c(ds_ptr obj, ds_ptr out) {
    ds_ptr sub = DS_FIELD_R(ds_ptr, obj, 0x20u);
    if (sub != 0) {
        DS_VCALL(sub, 0x04u, void (*)(ds_ptr, ds_ptr), sub, out);
        return;
    }
    DS_FIELD_W(s32, out, 0x00u, DS_FIELD_R(s32, obj, 0xb0u));
    DS_FIELD_W(s32, out, 0x04u, DS_FIELD_R(s32, obj, 0xb0u));
    DS_FIELD_W(s32, out, 0x08u, DS_FIELD_R(s32, obj, 0xb4u));
    DS_FIELD_W(s32, out, 0x0cu, DS_FIELD_R(s32, obj, 0xb4u));
    DS_FIELD_W(s32, out, 0x10u, DS_FIELD_R(s32, obj, 0xb8u));
    DS_FIELD_W(s32, out, 0x14u, DS_FIELD_R(s32, obj, 0xb8u));
}
