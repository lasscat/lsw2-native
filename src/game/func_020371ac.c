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

void func_020371ac(ds_ptr self) {
    ds_ptr obj;
    u8 a;
    u16 v;
    ds_ptr cond_obj;
    s32 cond_flag;

    if (DS_FIELD_R(ds_ptr, self, 0x24) != 0) {
        func_02018200(DS_FIELD_R(ds_ptr, self, 0x4), DS_FIELD_R(ds_ptr, self, 0x24), 0);
    }

    switch (DS_FIELD_R(u8, self, 0xd)) {
        case 0:
            a = DS_FIELD_R(u8, self, 0x1d);
            obj = DS_FIELD_R(ds_ptr, self, 0x4);
            DS_VCALL(obj, 0x24, void (*)(ds_ptr, u16, s32, s32, s32),
                     obj, DS_FIELD_R(u16, self, 0x10), (a != 0) ? 1 : 0,
                     DS_FIELD_R(u8, self, 0x1e) != 0 ? 1 : 0, 0);
            DS_FIELD_W(u8, self, 0xd, 1);
            return;
        case 1:
            a = DS_FIELD_R(u8, self, 0x1d);
            obj = DS_FIELD_R(ds_ptr, self, 0x4);
            if (a != 0 || ((((u32) DS_FIELD_R(u16, obj + 0x100u, 0x4e)) << 30u) >> 31u) != 1) {
                cond_obj = DS_FIELD_R(ds_ptr, self, 0x18);
                cond_flag = (s32) DS_FIELD_R(u8, self, 0x15);
                if (cond_obj != 0 &&
                    game_input_is_held((s32) DS_ADDR(data_021027f8), (s32) cond_obj, cond_flag) == 0) {
                    goto tail;
                }
                break;
            }
        tail:
            {
                cond_obj = DS_FIELD_R(ds_ptr, self, 0x18);
                cond_flag = (s32) DS_FIELD_R(u8, self, 0x15);
                if (cond_obj != 0 &&
                    game_input_is_held((s32) DS_ADDR(data_021027f8), (s32) cond_obj, cond_flag) == 0) {
                    DS_FIELD_W(u8, self, 0x14, 0);
                    DS_VCALL(obj, 0x24, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 0, 1, 0);
                }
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
    DS_FIELD_W(u16, self, 0x12, (u16) (v - 1u));
    if (v != 0) {
        return;
    }
    func_02037308(self);
}
