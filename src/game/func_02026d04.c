/* Converted from lsw2-cpp (func_02026d04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity to DS_VCALL (slot 0x24). */

void func_02026d04(ds_ptr self) {
    s32 p;
    u8 mode;

    if (DS_FIELD_R(u16, self, 0x212) != 0x5e && DS_FIELD_R(u16, self, 0x212) != 0x67) {
        return;
    }
    DS_FIELD_W(s32, self, 0x228, 4);
    p = DS_FIELD_R(s32, self, 0x1d0);
    if (p != 0) {
        p -= 4;
    }
    if (p == 0) {
        goto L_end;
    }
    p = DS_FIELD_R(s32, self, 0x1d0);
    if (p != 0) {
        p -= 4;
    }
    mode = DS_FIELD_R(u8, (ds_ptr)p, 0x5da);
    DS_FIELD_W(s32, self, 0x228, (s32)mode);
    switch (mode) {
        case 1:
            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8c, 0, 1, 0);
            break;
        case 2:
            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8d, 0, 1, 0);
            break;
        case 3:
            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8e, 0, 1, 0);
            break;
        default:
            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8b, 0, 1, 0);
            break;
    }
L_end:
    DS_FIELD_W(ds_ptr, self, 0x14, DS_ADDR(func_02026e7c));
    DS_FIELD_W(s32, self, 0x84, 0x10);
    DS_FIELD_W(u8, self, 0x226, 1);
    DS_FIELD_W(u8, self, 0x227, 0);
    if (DS_FIELD_R(u16, self, 0x212) == 0x5e) {
        if (DS_FIELD_R(s16, self, 0x220) != 0) {
            /* strh r2,[sp,#6]; ldrh r1,[sp,#6]; strh r1,[sp,#4]; strh r1,[r0,#0x20] -> write 0 */
            DS_FIELD_W(s16, self, 0x220, 0);
        }
    }
    DS_FIELD_W(ds_ptr, self, 0x120, self);
    func_020c3c34(self + 0xf4, (s32)DS_ADDR(func_02026f00), 0, 6, 2);
}
