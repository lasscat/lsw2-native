/* Converted from lsw2-cpp (func_02056a44) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Lowered decl-only C++ Entity vtable unit to DS_FIELD_R + DS_VCALL.
 * ARM (r0=arg0, r1=arg1 byte array):
 *   obj = func_02067080(arg0, arg1[0], arg1[1]);  if (obj == 0) return
 *   vcall(obj, 0x24, (obj, arg1[2], arg1[3]!=0, 1, [sp]=arg1[4]!=0))
 *   if (arg1[5] == 0) return
 *   part = func_0205e80c(0x10,0,4);  if (part == 0) return
 *   func_020941bc(part, obj, 0, arg1[5], [sp]=1)
 */
void func_02056a44(s32 arg0, ds_ptr arg1) {
    ds_ptr obj = (ds_ptr)func_02067080(arg0,
                    DS_FIELD_R(u8, arg1, 0x0), DS_FIELD_R(u8, arg1, 0x1));
    if (obj == 0) {
        return;
    }
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, u32, u32, u32, u32),
             obj, DS_FIELD_R(u8, arg1, 0x2),
             (DS_FIELD_R(u8, arg1, 0x3) != 0) ? 1u : 0u, 1u,
             (DS_FIELD_R(u8, arg1, 0x4) != 0) ? 1u : 0u);
    if (DS_FIELD_R(u8, arg1, 0x5) == 0) {
        return;
    }
    ds_ptr part = func_0205e80c(0x10u, 0u, 4);
    if (part == 0) {
        return;
    }
    func_020941bc(part, obj, 0, (s32)DS_FIELD_R(u8, arg1, 0x5), 1u);
}
