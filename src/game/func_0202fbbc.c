/* Converted from lsw2-cpp (func_0202fbbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity2FBBC to DS_VCALL */

// A three word position value with the assignment the original performs.
class Vec32FBBC {
public:
    s32 x, y, z;

    Vec32FBBC &operator=(const Vec32FBBC &other) {
        if (this != &other) {
            x = other.x;
            y = other.y;
            z = other.z;
        }
        return *this;
    }
};

#define ENT(obj) DS_FIELD_R(ds_ptr, obj, 4)

void func_0202fbbc(ds_ptr obj, s32 a1, s32 a2) {
    s32 code;
    if (a2 == -1) {
        code = DS_ADDR(data_020ef582)[DS_FIELD_R(u8, ENT(obj), 0x6bb) * 24];
    } else {
        code = a2;
    }
    if (DS_ADDR(data_020ef582)[DS_FIELD_R(u8, ENT(obj), 0x6bb) * 24] == 2) {
        code = 2 + (DS_FIELD_R(u8, obj, 0x1e) & 1 ? 1 : 0);
    }

    DS_FIELD_R(u8, obj, 0x1e) ^= 1;

    u32 *ent = (u32 *) ENT(obj);
    u32 *p   = DS_FIELD_R(ds_ptr, ent, 0x30);
    Vec32FBBC v;
    v.x = DS_FIELD_R(u32, ent, 0xb0);
    v.y = DS_FIELD_R(u32, ent, 0xb4);
    v.z = DS_FIELD_R(u32, ent, 0xb8);
    if (p != 0) {
        v = *(Vec32FBBC *) ((u8 *) p + 4);
    }

    ds_ptr e = (ds_ptr)ENT(obj);
    s32 res        = DS_VCALL(e, 0x44u, s32 (*)(ds_ptr), e);
    func_02010c6c(ENT(obj), code, 0, res, DS_FIELD_R(u8, e, 0x5da), &v, a1, 0);
}
