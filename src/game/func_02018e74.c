/* Converted from lsw2-cpp (func_02018e74) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

struct Obj;

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
//
// The objects in DS_ADDR(data_02109358) are also declared as "EntityE4EC" in
// src/auto/func_0200e4ec.cpp; a shared header needs coordinator design.
/* Lowered decl-only C++ vtable class Entity18E74 to DS_VCALL */

void func_02018e74(ds_ptr obj, ds_ptr arg) {
    switch (DS_FIELD_R(u16, arg, 0xc)) {
        case 1:
            if (arg == DS_ADDR(data_02109358)[DS_FIELD_R(u32, obj, 0x1bc)]) {
                return;
            }
            /* fall through */
        case 2:
            if (DS_FIELD_R(u8, arg, 0x6bb) == 0xb) {
                if (func_0202ca70(&DS_FIELD_R(u8, arg, 0x5e0), 7, obj, 2) == 0) {
                    func_020190b4(obj, arg, 0x28);
                    return;
                }
            }
            DS_VCALL(arg, 0x2cu, void (*)(ds_ptr, ds_ptr, u8, u8), arg, obj, DS_FIELD_R(u8, obj, 0x1c4), DS_FIELD_R(u8, DS_ADDR(data_020f4d13), DS_FIELD_R(u8, obj, 0x1c3) * 12));
            func_02019554(obj);
            return;
        case 4:
            break;
        default:
            return;
    }
    DS_VCALL(arg, 0x2cu, void (*)(ds_ptr, ds_ptr, u8, u8), arg, obj, DS_FIELD_R(u8, obj, 0x1c4), DS_FIELD_R(u8, DS_ADDR(data_020f4d13), DS_FIELD_R(u8, obj, 0x1c3) * 12));
    func_02019554(obj);
}
