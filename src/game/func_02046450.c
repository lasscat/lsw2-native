/* Converted from lsw2-cpp (func_02046450) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interface: the observed vtable slot is declared.
 * Declarations only: the original vtable stays in the ROM data. */
/* Lowered decl-only C++ vtable class Actor46450 to DS_VCALL */

void func_02046450(ds_ptr arg0) {
    u16 res;
    volatile u16 tmp;

    DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, arg0, 4), 8) |= 0x200;
    func_0204a1c4((u8 *) DS_FIELD_R(ds_ptr, arg0, 4) + 0x5ce);
    ((ds_ptr) DS_FIELD_R(ds_ptr, arg0, 4))->unknown24(0x46, 0, 1, 0);
    func_02004b78(DS_FIELD_R(ds_ptr, arg0, 0x10), 7);
    func_0201807c(&res, DS_FIELD_R(ds_ptr, arg0, 0x10), (u8 *) DS_FIELD_R(ds_ptr, arg0, 4) + 0xb0, 0);
    tmp = res;
    {
        void *q = DS_FIELD_R(ds_ptr, arg0, 0x10);
        if (DS_FIELD_R(u16, q, 0xca) != res) {
            DS_FIELD_W(u16, q, 0xca, res);
            DS_FIELD_W(u8, q, 0xd0, 1);
        }
    }
    if (func_02062ae4(0x64) < 0x32) {
        func_020b95bc(0x14, DS_FIELD_R(ds_ptr, arg0, 4));
    }
    DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 4), 0x1a8) |= 2;
}
