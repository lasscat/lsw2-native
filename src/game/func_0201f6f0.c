/* Converted from lsw2-cpp (func_0201f6f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity1F6F0 to DS_VCALL */

/* Second argument is passed by value and the function is variadic, so the
 * compiler keeps it in the register save area and reads it back from there
 * before the call (same shape as func_0200cad8). */
typedef struct {
    s32 v;} UnkVal;

/* Halfword at offset 0x14e of the object; bit 1 is the flag tested here. */
typedef struct {
    u16 flag_a : 1;
    u16 flag_b : 1;} UnkFlags;

void func_0201f6f0(ds_ptr self, s32 arg1, ...) {
    switch (DS_FIELD_R(u8, self, 0x1bc)) {
        case 0:
        case 1:
        case 5:
            break;
        case 2:
            if (((UnkFlags *) (self + 0x14e))->flag_b == 1) {
                ds_ptr other = (ds_ptr)func_02017800(self, 0);
                if (other != 0) {
                    DS_VCALL(other, 0x50u, void (*)(ds_ptr), other);
                }
                u16 v = DS_FIELD_R(u16, self, 0x212);
                if (v != 0x20) {
                    if (v == 0xdc || v == 0xc6) {
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8c, 0, 1, 0);
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x58, 0, 1, 0);
                    }
                    void *g = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4);
                    func_020675d8((void *) ((u8 *) g + 0x28), DS_FIELD_R(u8, self, 0x1d9));
                    DS_FIELD_W(u8, self, 0x1bc, 5);
                    DS_FIELD_W(u32, self, 0x194, 0);
                    func_0201270c(self, 0);
                } else {
                    DS_FIELD_W(u16, self, 0x1be, 0x96);
                    DS_FIELD_W(u8, self, 0x1bc, 3);
                }
            }
            break;
        case 3:
            DS_FIELD_W(s16, self, 0x1be, DS_FIELD_R(s16, self, 0x1be) - 1);
            if (DS_FIELD_R(s16, self, 0x1be) != 0) {
                break;
            }
            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x56, 0, 1, 1);
            DS_FIELD_W(u16, self, 0x14e, (DS_FIELD_R(u16, self, 0x14e) & ~1) | 1);
            DS_FIELD_W(u16, self, 0x14e, DS_FIELD_R(u16, self, 0x14e) & ~2);
            {
                ds_ptr other = (ds_ptr)func_02017800(self, 0);
                if (other != 0) {
                    s8 a = DS_FIELD_R(s8, other, 0x1d8);
                    u8 b = DS_FIELD_R(u8, other, 0x1dc);
                    if (a != b) {
                        DS_VCALL(other, 0x54u, void (*)(ds_ptr), other);
                    }
                }
            }
            DS_FIELD_W(u8, self, 0x1bc, 4);
            break;
        case 4:
            if (((UnkFlags *) (self + 0x14e))->flag_b == 1) {
                DS_FIELD_W(u8, self, 0x1bc, 1);
                DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 1, 1, 0);
                DS_FIELD_W(u16, self, 0x14e, DS_FIELD_R(u16, self, 0x14e) & ~1);
            }
            break;
    }
    func_02012744(self, arg1);
}
