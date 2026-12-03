/* Converted from lsw2-cpp (func_02010828) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Sub10828 to DS_VCALL */

class Entity10828 {
public:
    u8 unknown00[0x0c];
    u16 field_0x0c;
    u8 unknown0e[0xc6];
    Sub10828 sub_0xd4;
    u8 unknownd8[0x70];
    u32 field_0x148;
    u8 unknown14c[0x36];
    u16 field_0x182;
};

void func_02010828(ds_ptr self_va, ds_ptr arg1, s32 arg2, s32 arg3, u8 arg4) {
    Entity10828 *self = (self_va != 0u) ? DS_PTR(Entity10828, self_va) : NULL;
    if (arg1 == 0) {
        return;
    }
    u16 old_state = self->field_0x182;
    self->sub_0xd4.unknown08(arg1, arg2, arg3, arg4);
    u16 state = self->field_0x182;
    if (state == 0 || state == 9) {
        u32 f = self->field_0x0c;
        if (f - 1 <= 1) {
            if (old_state != state) {
                u32 v            = self->field_0x148;
                v                = v ? (u32) DS_FIELD_R(u16, DS_FIELD_R(u32, v, 8), 4) << 12 : 0;
                s32 range        = ((s32) v) >> 12;
                s32 r            = func_02062a7c(0, range - 1);
                volatile u32 val = r << 12;
                func_0209f948((u8 *) self + 0xd4, r << 12);
            }
        }
    }
    u32 w = DS_FIELD_R(u16, arg1, 0);
    if (w < 0x78 || w > 0xa0) {
        func_02010a24(self, DS_FIELD_R(u16, arg1, 4));
    }
}
