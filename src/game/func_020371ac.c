/* Converted from lsw2-cpp (func_020371ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// Flag word at object offset 0x14e. The original code tests bit 1 of it as a
// one-bit field, which is what the shift pair (lsl #30 / lsr #31) encodes.
typedef struct {
    u16 r0 : 1;
    u16 bit1 : 1;
    u16 r1 : 14;} M2C_B;

#define M2C_COND()                                                                                                       \
    (DS_FIELD_R(ds_ptr, self, 0x18) != 0 &&                                                                              \
     func_0205d060((void *) DS_ADDR(data_021027f8), (s32) DS_FIELD_R(ds_ptr, self, 0x18), DS_FIELD_R(u8, self, 0x15)) == 0)

void func_020371ac(ds_ptr self) {
    u8 a;
    u8 b;
    u16 v;

    if (DS_FIELD_R(ds_ptr, self, 0x24) != 0) {
        func_02018200((void *) DS_FIELD_R(ds_ptr, self, 0x4), (s32) DS_FIELD_R(ds_ptr, self, 0x24), 0);
    }

    switch (DS_FIELD_R(u8, self, 0xd)) {
        case 0:
            a = DS_FIELD_R(u8, self, 0x1d);
            b = DS_FIELD_R(u8, self, 0x1e);
            DS_FIELD_R(ds_ptr, self, 0x4)->action(DS_FIELD_R(u16, self, 0x10), a != 0, b != 0, 0);
            DS_FIELD_W(u8, self, 0xd, 1);
            return;
        case 1:
            a = DS_FIELD_R(u8, self, 0x1d);
            if (a != 0 || ((M2C_B *) ((u8 *) DS_FIELD_R(ds_ptr, self, 0x4) + 0x14e))->bit1 != 1) {
                if (M2C_COND()) {
                    goto tail;
                }
                break;
            }
        tail:
            if (M2C_COND()) {
                DS_FIELD_W(u8, self, 0x14, 0);
                DS_FIELD_R(ds_ptr, self, 0x4)->action(0, 0, 1, 0);
            }
            func_02037308(self);
            break;
        default:
            return;
    }

    if (DS_FIELD_R(u8, self, 0x1c) == 0) {
        return;
    }
    v                            = DS_FIELD_R(u16, self, 0x12);
    DS_FIELD_W(u16, self, 0x12, v - 1);
    if (v != 0) {
        return;
    }
    func_02037308(self);
}
