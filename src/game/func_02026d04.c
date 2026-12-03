/* Converted from lsw2-cpp (func_02026d04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_02026d04(ds_ptr self) {
    s32 p;

    if (DS_FIELD_R(u16, self, 0x212) != 0x5e && DS_FIELD_R(u16, self, 0x212) != 0x67) {
        return;
    }
    DS_FIELD_W(s32, self, 0x228, 4);
    p                             = DS_FIELD_R(s32, self, 0x1d0);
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
    DS_FIELD_W(s32, self, 0x228, DS_FIELD_R(u8, (void *) p, 0x5da));
    switch (DS_FIELD_R(s32, self, 0x228)) {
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
    DS_FIELD_W(s32, self, 0x14, (s32) (void *) &func_02026e7c);
    DS_FIELD_W(s32, self, 0x84, 0x10);
    DS_FIELD_W(u8, self, 0x226, 1);
    DS_FIELD_W(u8, self, 0x227, 0);
    if (DS_FIELD_R(u16, self, 0x212) == 0x5e) {
        if (DS_FIELD_R(s16, self, 0x220) != 0) {
            volatile u16 v0               = 0;
            u16 t                         = v0;
            volatile u16 v1               = t;
            DS_FIELD_W(s16, self, 0x220, t);
        }
    }
    DS_FIELD_W(s32, self, 0x120, (s32) self);
    func_020c3c34((void *) (self + 0xf4), (s32) (void *) &func_02026f00, 0, 6, 2);
}
