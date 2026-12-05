/* Converted from lsw2-cpp (func_02018e74) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity18E74 to DS_VCALL at slot 0x2c.
 * Objects referenced by data_02109358 are declared as EntityE4EC in
 * src/auto/func_0200e4ec.cpp; a shared header needs coordinator design. */

typedef void (*FnSlot2C)(ds_ptr, ds_ptr, u8, u8);

void func_02018e74(ds_ptr obj, ds_ptr arg) {
    u32 idx;

    switch (DS_FIELD_R(u16, arg, 0xC)) {
        case 1:
            idx = DS_FIELD_R(u32, obj, 0x1BC);
            if (arg == DS_FIELD_R(u32, DS_ADDR(data_02109358), idx * 4u)) {
                return;
            }
            /* fall through */
        case 2:
            if (DS_FIELD_R(u8, arg, 0x6BB) == 0xB) {
                if (func_0202ca70(arg + 0x5E0, 7, obj, 2) == 0) {
                    func_020190b4(obj, arg, 0x28u);
                    return;
                }
            }
            DS_VCALL(arg, 0x2Cu, FnSlot2C, arg, obj, DS_FIELD_R(u8, obj, 0x1C4),
                     DS_FIELD_R(u8, DS_ADDR(data_020f4d13),
                                (u32)DS_FIELD_R(u8, obj, 0x1C3) * 12u));
            func_02019554(obj);
            return;
        case 4:
            break;
        default:
            return;
    }
    DS_VCALL(arg, 0x2Cu, FnSlot2C, arg, obj, DS_FIELD_R(u8, obj, 0x1C4),
             DS_FIELD_R(u8, DS_ADDR(data_020f4d13),
                        (u32)DS_FIELD_R(u8, obj, 0x1C3) * 12u));
    func_02019554(obj);
}
