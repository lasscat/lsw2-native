/* Converted from lsw2-cpp (func_02042da0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u16 f0 : 1;
    u16 f1 : 1;} UnkFlags;

/* Lowered decl-only C++ vtable class Obj to DS_VCALL */

void func_02042da0(ds_ptr arg0) {
    s32 flag;

    switch (DS_FIELD_R(u8, arg0, 0xd)) {
        case 0:
            if ((DS_FIELD_R(s32, DS_FIELD_R(s32, arg0, 4), 0x1b8) & 0x2000000) && DS_FIELD_R(s32, arg0, 0x10) != 0) {
                ((ds_ptr) (void *) DS_FIELD_R(s32, arg0, 4))->m(0x6b, 1, 1, 0);
                func_02001990((void *) DS_FIELD_R(s32, arg0, 4), 0);
                DS_FIELD_W(s32, arg0, 0x14, func_020aa8f0(func_020aaeb4(), DS_FIELD_R(s32, arg0, 0x10) + 0xb0, 1, 0, 0xff, 0));
                func_02018200((void *) DS_FIELD_R(s32, arg0, 4), (void *) DS_FIELD_R(s32, arg0, 0x10), 0);
                flag = DS_FIELD_R(s32, DS_FIELD_R(s32, arg0, 0x10), 0x34) != 0;
                if (flag) {
                    func_02006b74((void *) DS_FIELD_R(s32, arg0, 4),
                                  *(Vec3 *) (DS_FIELD_R(s32, DS_FIELD_R(s32, arg0, 0x10), 0x34) + 4));
                }
                DS_FIELD_W(u8, arg0, 0xd, 1);
                return;
            }
            DS_FIELD_W(u8, DS_FIELD_R(s32, arg0, 4), 0x6ba, 0);
            DS_FIELD_R(u8, arg0, 0xc) |= 1;
            return;
        case 1:
            if (((UnkFlags *) ((s8 *) DS_FIELD_R(s32, arg0, 0x10) + 0x14e))->f1 == 1) {
                DS_FIELD_W(u8, arg0, 0xd, 4);
                return;
            }
            flag = DS_FIELD_R(s32, DS_FIELD_R(s32, arg0, 0x10), 0x34) != 0;
            if (flag) {
                func_02006b74((void *) DS_FIELD_R(s32, arg0, 4),
                              *(Vec3 *) (DS_FIELD_R(s32, DS_FIELD_R(s32, arg0, 0x10), 0x34) + 4));
            }
            return;
        case 4:
            func_020aa84c(func_020aaeb4(), (void *) (DS_FIELD_R(s32, arg0, 0x10) + 0xb0));
            DS_FIELD_W(u8, DS_FIELD_R(s32, arg0, 4), 0x6ba, 0);
            ((ds_ptr) (void *) DS_FIELD_R(s32, arg0, 4))->m(0, 1, 1, 0);
            func_02001990((void *) DS_FIELD_R(s32, arg0, 4), 1);
            DS_FIELD_R(u8, arg0, 0xc) |= 1;
            return;
        default:
            return;
    }
}
