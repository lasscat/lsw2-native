/* Converted from lsw2-cpp (func_0207009c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interfaces: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtables remain in the ROM data.
/* Lowered decl-only C++ vtable class ObjectB0CD4 to DS_VCALL */

/* Lowered decl-only C++ vtable class ObjectB348 to DS_VCALL */

/* Lowered decl-only C++ vtable class Object7009c to DS_VCALL */

#define PTR(base, off) ((void *) ((s8 *) (base) + (off)))

void func_0207009c(ds_ptr obj) {
    if (DS_FIELD_R(u16, data_021092f4->unknown00(0), 0x66) & 1) {
        if (func_0207300c() != 0) {
            return;
        }
        func_0205ce5c(DS_ADDR(data_021027f8), 2);
        func_020730d0(2);
        func_02073054(2);
        func_0205365c((s32 *) PTR(obj, 0x28), 0);
        func_0206574c(PTR(obj, 0x5c), 6, -2);
        func_02065be8(PTR(obj, 0x5c), 1, 127, 12, func_02066708(122), 1);
        func_0206574c(PTR(obj, 0x5c), 0, -2);
        return;
    }

    DS_FIELD_W(u32, obj, 0x90, 1);
    DS_GLOBAL(ds_ptr, data_0210b348)->unknown08();
    func_0207086c(obj);
    DS_FIELD_W(u32, obj, 0x8c, 14);
    DS_VCALL(obj, 0x0cu, void (*)(ds_ptr), obj);
}
