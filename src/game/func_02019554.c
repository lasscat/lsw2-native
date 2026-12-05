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
    u8 state = DS_FIELD_R(u8, obj, 0x1c3);
    u16 stateWord;

    if (DS_FIELD_R(u8, DS_ADDR(data_020f4d15), (u32)state * 0xc) != 0xc9) {
        func_020b9584(DS_FIELD_R(u8, DS_ADDR(data_020f4d15), (u32)state * 0xc), obj + 0xb0);
    }
    switch (state) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 10:
        case 12:
            func_020186ec(
                DS_FIELD_R(ds_ptr, obj, 0x1c8),
                obj + 0xb0,
                (u16)(DS_FIELD_R(u16, obj, 0xca) + ROT_QUARTER_TURN));
            break;
        case 7:
            func_020186ec(DS_FIELD_R(ds_ptr, obj, 0x1c8), obj + 0xb0, DS_FIELD_R(u16, obj, 0xca));
            func_020186ec(DS_FIELD_R(ds_ptr, obj, 0x1cc), obj + 0xb0, DS_FIELD_R(u16, obj, 0xca));
            break;
    }
    stateWord = DS_FIELD_R(u16, DS_ADDR(data_020f4d0e), (u32)state * 0xc);
    if (stateWord != STATE_NONE) {
        func_0209f590(obj + 0xd4);
        func_0209f53c((s32)(obj + 0xd4), (u32)stateWord);
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 0, 1, 0);
        DS_FIELD_W(u8, obj, 0x1c1, 1);
        func_020108f4(obj, 1, 1);
    } else {
        DS_FIELD_W(u32, obj, 0x8, DS_FIELD_R(u32, obj, 0x8) | 2);
    }
}
