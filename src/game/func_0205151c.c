/* Converted from lsw2-cpp (func_0205151c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Fixed-point 12.12 position/velocity triple.
typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;} Vec3;

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
// The vtable address point of this class is 0x020fd1d0.
/* Lowered decl-only C++ vtable class Mover to DS_VCALL */

ds_ptr func_0205151c(ds_ptr self) {
    Vec3 a;
    Vec3 b;

    // The three components are read into temporaries first; the compiler keeps
    // them in registers and stores them back in ascending order.
    s32 t2 = DS_FIELD_R(s16, self, 0x4) << 12;
    s32 t1 = DS_FIELD_R(s16, self, 0x2) << 12;
    s32 t0 = DS_FIELD_R(s16, self, 0x0) << 12;
    a.x    = t0;
    a.y    = t1;
    a.z    = t2;
    s32 u2 = DS_FIELD_R(u16, self, 0xc) << 12;
    s32 u1 = DS_FIELD_R(u16, self, 0xa) << 12;
    s32 u0 = DS_FIELD_R(u16, self, 0x8) << 12;
    b.x    = u0;
    b.y    = u1;
    b.z    = u2;

    void *obj = func_0205e80c(0x1d8, 0, 4);
    if (obj != 0) {
        obj = func_0201cba8(obj, 0x800, &b, DS_FIELD_R(u8, self, 0xe), DS_FIELD_R(u8, self, 0x10),
                            DS_FIELD_R(u8, self, 0x11), DS_FIELD_R(u8, self, 0x12), DS_FIELD_R(u8, self, 0x13), 0);
    }
    ((ds_ptr) obj)->setPosition(&a);
    return obj;
}
