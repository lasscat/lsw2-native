/* Converted from lsw2-cpp (func_0201fc2c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// Table entry addressed with a 16 byte stride.
typedef struct Entry1FC2C {
    u8 v;
    u8 pad[15];} Entry1FC2C;

void func_0201fc2c(ds_ptr obj, ds_ptr arg1) {
    int flag = 0;

    if (DS_FIELD_R(u16, obj, 0x212) == 0xb1) {
        u16 v = DS_FIELD_R(u16, arg1, 0x6e8);
        if (v != 0xfa) {
            u8 *res = (u8 *) func_0208dad8(v);
            if (DS_FIELD_R(u8, res, 0x20) == DS_ADDR(data_020f03b2)[DS_FIELD_R(u16, obj, 0x212)].v) {
                flag = 1;
            }
        }
    }
    if (flag == 0) {
        return;
    }

    u8 state = DS_FIELD_R(u8, obj, 0x1bc);
    if (state == 1 || state == 2) {
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8b, 0, 1, 0);
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x7a, 0, 1, 0);
        DS_FIELD_W(u32, obj, 0x21c, (u32) func_02017800(obj, 0));
        ((ds_ptr) DS_FIELD_R(u32, obj, 0x21c))->action(0x56, 0, 1, 0);
        DS_FIELD_W(u8, obj, 0x1bc, 3);
    } else if (state == 4 || state == 5) {
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 1);
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8b, 0, 1, 1);
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x7a, 0, 1, 1);
        DS_FIELD_W(u32, obj, 0x21c, (u32) func_02017800(obj, 0));
        ((ds_ptr) DS_FIELD_R(u32, obj, 0x21c))->action(0x56, 0, 1, 1);
        DS_FIELD_W(u8, obj, 0x1bc, 6);
    }
}
