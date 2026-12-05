/* Converted from lsw2-cpp (func_02094930) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Lowered decl-only C++ vtable class Sub70 to DS_VCALL.
 * ARM: r0=self, r1=a1, r2=a2, r3=cmd.
 *   ldrb r3,[r4,#3] / cmp 1 -> func_020949b8(self,a1,cmd[4],1)
 *   ldrb r2,[r4,#2] / cmp 0 -> obj=func_0205e80c(0x14,3,4)
 *                              func_0209435c(obj,a1,a2,cmd) if obj!=0
 *   self+0x70 vtable slot 0x8 called with (self+0x70, obj)
 *   else -> func_02095bd0(self,a1,cmd)
 */
void func_02094930(ds_ptr self, ds_ptr a1, u32 a2, ds_ptr cmd) {
    ds_ptr sub = self + 0x70u;
    if (DS_FIELD_R(u8, cmd, 0x3) == 1) {
        func_020949b8(self, a1, (s32)DS_FIELD_R(u8, cmd, 0x4), 1u);
        return;
    }
    if (DS_FIELD_R(u8, cmd, 0x2) == 0) {
        ds_ptr obj = func_0205e80c(0x14u, 3u, 4);
        if (obj != 0) {
            func_0209435c(obj, a1, (s16)a2, (s32)cmd);
        }
        DS_VCALL(sub, 0x8u, void (*)(ds_ptr, ds_ptr), sub, obj);
    } else {
        func_02095bd0(self, a1, cmd);
    }
}
