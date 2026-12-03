/* Converted from lsw2-cpp (func_02019554) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class CObj to DS_VCALL */

typedef struct {
    u16 v;} Angle;

typedef struct {
    Angle x;
    Angle y;
    Angle z;} Rot;

typedef void (*VFn)(void *, s32, s32, s32, s32);

enum {
    ROT_QUARTER_TURN = 0x4000,
    STATE_NONE       = 0x276,
};

// Per-state setup of an object: plays the state's sound, aims the attached parts, starts the animation.
void func_02019554(ds_ptr obj) {
    u8 *o = obj;
    Rot rot;

    if (DS_ADDR(data_020f4d15)[o[0x1c3] * 12] != 0xc9) {
        func_020b9584(DS_ADDR(data_020f4d15)[o[0x1c3] * 12], o + 0xb0);
    }
    switch (o[0x1c3]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 10:
        case 12:
            rot.y.v = ROT_QUARTER_TURN;
            rot.x.v = ROT_QUARTER_TURN;
            rot.z.v = *(u16 *) (o + 0xca) + ROT_QUARTER_TURN;
            func_020186ec(*(void **) (o + 0x1c8), o + 0xb0, rot.z);
            break;
        case 7:
            func_020186ec(*(void **) (o + 0x1c8), o + 0xb0, *(Angle *) (o + 0xca));
            func_020186ec(*(void **) (o + 0x1cc), o + 0xb0, *(Angle *) (o + 0xca));
            break;
    }
    if (*(u16 *) (DS_ADDR(data_020f4d0e) + o[0x1c3] * 12) != STATE_NONE) {
        func_0209f590(o + 0xd4);
        func_0209f53c(o + 0xd4, *(u16 *) (DS_ADDR(data_020f4d0e) + o[0x1c3] * 12));
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 0, 1, 0);
        o[0x1c1] = 1;
        func_020108f4(o, 1, 1);
    } else {
        *(u32 *) (o + 8) |= 2;
    }
}
