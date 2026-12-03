/* Converted from lsw2-cpp (func_02050b48) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;} Vec3;

ds_ptr func_02050b48(ds_ptr obj, s32 arg1, s32 arg2) {
    DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xa6, DS_FIELD_R(u8, obj, 0xa));
    DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xa8, DS_FIELD_R(u8, obj, 0xb));
    DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xaa, DS_FIELD_R(u8, obj, 0xc));
    DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xac, DS_FIELD_R(u8, obj, 0xd));
    DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xae, DS_FIELD_R(u8, obj, 0xe));
    DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xb0, DS_FIELD_R(u8, obj, 0xf));

    s32 vz = DS_FIELD_R(s16, obj, 4) << 12;
    s32 vy = DS_FIELD_R(s16, obj, 2) << 12;
    s32 vx = DS_FIELD_R(s16, obj, 0) << 12;
    Vec3 v;
    v.x = vx;
    v.y = vy;
    v.z = vz;

    ds_ptr res = func_020508f8(0x48, &v, DS_FIELD_R(u8, obj, 0x11), DS_FIELD_R(u8, obj, 0x12), DS_FIELD_R(u16, obj, 8));
    func_02083cd8(DS_ADDR(data_021098d0), res, arg1, arg2);
    if (DS_FIELD_R(u8, obj, 0x13) != 0) {
        func_0202c498(&DS_FIELD_R(u8, res, 0x5e0), 0xb);
        DS_VCALL(res, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), res, 9, 1, 1, 0);
    }
    func_02003998(res, DS_FIELD_R(u8, obj, 0x10));
    return res;
}
