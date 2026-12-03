/* Converted from lsw2-cpp (func_020431a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// Leading fields of the constructed object.
typedef struct Obj431A0 {
    u32 vptr;
    ds_ptr owner;} Obj431A0;

ds_ptr func_020431a0(ds_ptr self_va, ds_ptr arg1) {
    Obj431A0 *self = (self_va != 0u) ? DS_PTR(Obj431A0, self_va) : NULL;
    *(u32 *) ((s8 *) self + 0)  = DS_ADDR(data_020fdbc4);
    *(u32 *) ((s8 *) self + 4)  = (u32) arg1;
    *(u8 *) ((s8 *) self + 0xc) = 0;
    *(u8 *) ((s8 *) self + 0xd) = 0;
    *(u32 *) ((s8 *) self + 0)  = DS_ADDR(data_020fe264);

    void *obj = func_0205e824(980);
    if (obj != 0) {
        *(u32 *) ((s8 *) obj + 0) = 0;
        func_02027ff0((s8 *) obj + 4);
        *(u32 *) ((s8 *) obj + 0xc)  = (u32) self;
        *(u32 *) ((s8 *) obj + 0x14) = 0;
        *(u32 *) ((s8 *) obj + 0x18) = 0;
        *(u32 *) ((s8 *) obj + 0x1c) = 0;
        *(u32 *) ((s8 *) obj + 0x20) = 0;
        *(u16 *) ((s8 *) obj + 0x24) = 0xffff;
        *(u32 *) ((s8 *) obj + 0x28) = 0;
        if (*(u16 *) ((s8 *) obj + 0x24) != 0xffff) {
            func_0205ab6c(*(u16 *) ((s8 *) obj + 0x24));
            *(u16 *) ((s8 *) obj + 0x24) = 0xffff;
            *(u32 *) ((s8 *) obj + 0x28) = 0;
        }
        void *res                    = func_0205ab1c(0xe5b);
        *(u32 *) ((s8 *) obj + 0x28) = (u32) res;
        if (res != 0) {
            *(u16 *) ((s8 *) obj + 0x24) = 0xe5b;
        }
        *(u16 *) ((s8 *) obj + 0x2c) = 0xffff;
        *(u32 *) ((s8 *) obj + 0x30) = 0;
        if (*(u16 *) ((s8 *) obj + 0x2c) != 0xffff) {
            func_0205ab6c(*(u16 *) ((s8 *) obj + 0x2c));
            *(u16 *) ((s8 *) obj + 0x2c) = 0xffff;
            *(u32 *) ((s8 *) obj + 0x30) = 0;
        }
        void *res2                   = func_0205ab30(0x1044);
        *(u32 *) ((s8 *) obj + 0x30) = (u32) res2;
        if (res2 != 0) {
            *(u16 *) ((s8 *) obj + 0x2c) = 0x1044;
        }
        func_020bbfe8((s8 *) obj + 52);
        func_020bbeb0((s8 *) obj + 52, *(u32 *) ((s8 *) obj + 0x28));
        func_020bbf78((s8 *) obj + 52, (s8 *) obj + 36, *(u32 *) ((s8 *) obj + 0x30), 1);
        *(u8 *) ((s8 *) obj + 0x3d0) = 0;
        ds_ptr owner                = self->owner;
        *(u32 *) ((s8 *) obj + 0x10) = (u32) owner;
        *(u32 *) ((s8 *) owner + 8) |= (u32) 1 << 25;
    }
    *(u32 *) ((s8 *) self + 0x10)         = (u32) obj;
    *(u32 *) ((s8 *) self->owner + 0x690) = (u32) self;
    DS_VCALL(arg1, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), arg1, 0, 1, 1, 0);
    return self;
}
