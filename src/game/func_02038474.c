/* Converted from lsw2-cpp (func_02038474) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity38474 to DS_VCALL */

#define ENT(o) (*(ds_ptr *) ((s8 *) (o) + 4))

void func_02038474(ds_ptr self) {
    switch (DS_FIELD_R(u8, self, 0xd)) {
        case 0:
            switch (DS_FIELD_R(u8, self, 0xe)) {
                case 0:
                    ENT(self)->action(0x43, 0, 1, 0);
                    DS_FIELD_R(u32, ENT(self), 0x194) &= ~0x100;
                    break;
                case 1:
                    ENT(self)->action(0x34, 0, 1, 0);
                    DS_FIELD_R(u32, ENT(self), 0x194) &= ~0x1000;
                    break;
            }
            DS_FIELD_W(u8, self, 0xd, 1);
            break;
        case 1:
            if (((u32) (DS_FIELD_R(u16, ENT(self), 0x14e) << 0x1e) >> 0x1f) != 1) {
                return;
            }
            DS_FIELD_W(u8, ENT(self), 0x1ad, 0);
            DS_FIELD_R(u32, ENT(self), 0x194) |= DS_FIELD_R(u32, DS_ADDR(data_020ef590), DS_FIELD_R(u8, ENT(self), 0x6bb) * 24);
            DS_FIELD_R(u8, self, 0xc) |= 1;
            break;
    }
}
