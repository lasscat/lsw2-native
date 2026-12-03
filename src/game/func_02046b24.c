/* Converted from lsw2-cpp (func_02046b24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// Owner object; the entity it acts on lives at offset 0x4.
class Trigger {
public:
    u32 unk00;
    ds_ptr entity;
};

void func_02046b24(ds_ptr self) {
    func_02046bb8(self, 1);
    if (DS_FIELD_R(u8, self, 0xe) != 0) {
        DS_FIELD_W(u8, self, 0xd, 5);
        DS_FIELD_W(u8, self, 0x16, func_0208e190(self->entity));
        DS_FIELD_W(u8, self, 0x1b, 1);
        u8 state                    = DS_FIELD_R(u8, self, 0x16);
        if (state == 7) {
            DS_FIELD_W(u8, self, 0x16, 0x1b);
        }
        state = DS_FIELD_R(u8, self, 0x16);
        DS_VCALL(self->entity, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self->entity, DS_ADDR(data_020ed2eb)[state * 16], 1, 1, 0);
    } else {
        DS_FIELD_W(u8, self, 0xd, 0);
    }
}
