/* Converted from lsw2-cpp (func_020983a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Lowered decl-only C++ Obj983A0 vtable unit to DS_FIELD_* + DS_VCALL.
 * ARM (r0=arg0, r1=arg1):
 *   if (DS_GLOBAL(s32, data_027e02a8) & 0x40):
 *       payload[0] = vcall(arg1, 0x08, (arg1))    (return s32)
 *       payload[1..3] = *(s32*)(arg0+4/8/0xc)
 *       func_020b04f0(DS_ADDR(data_0210794c), 0x38, payload, 0xff)
 *       return
 *   if (arg1 + 0x6a0 != arg0 + 4):
 *       *(arg1+0x6a0/0x6a4/0x6a8) = *(s32*)(arg0+4/8/0xc)
 */
void func_020983a0(ds_ptr arg0, ds_ptr arg1) {
    if ((DS_GLOBAL(s32, data_027e02a8) & 0x40) != 0) {
        ds_ptr mark = ds_stack_mark();
        ds_ptr payload = ds_stack_alloc(0x1cu);
        DS_FIELD_W(s32, payload, 0x0, DS_VCALL(arg1, 0x08u, s32 (*)(ds_ptr), arg1));
        DS_FIELD_W(s32, payload, 0x4, DS_FIELD_R(s32, arg0, 0x4));
        DS_FIELD_W(s32, payload, 0x8, DS_FIELD_R(s32, arg0, 0x8));
        DS_FIELD_W(s32, payload, 0xc, DS_FIELD_R(s32, arg0, 0xc));
        func_020b04f0(DS_ADDR(data_0210794c), 0x38u, payload, 0xffu);
        ds_stack_restore(mark);
        return;
    }
    if (arg1 + 0x6a0u != arg0 + 0x4u) {
        DS_FIELD_W(s32, arg1, 0x6a0, DS_FIELD_R(s32, arg0, 0x4));
        DS_FIELD_W(s32, arg1, 0x6a4, DS_FIELD_R(s32, arg0, 0x8));
        DS_FIELD_W(s32, arg1, 0x6a8, DS_FIELD_R(s32, arg0, 0xc));
    }
}
