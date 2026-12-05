/* Converted from lsw2-cpp (func_0200e738) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    u16 v;} UnkVal;

typedef struct {
    u8 pad[0x1c];
    u8 kind;
    u8 pad2[0x11];
    u8 f2e;
    u8 f2f;
    Vec3 f30;} Other;

#define G68 DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68)
#define GSH DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, G68, 0x38c), 0x4)
#define GARRAY DS_FIELD_R(s32, GSH, 0x38)

void func_0200e738(ds_ptr arg0, ds_ptr arg1) {
    Other *other = DS_PTR(Other, arg1);
    ds_ptr global;
    s16 temp_r4;
    u8 temp_r6;
    u8 kind;

    DS_FIELD_W(ds_ptr, arg0, 0x808, arg1);
    func_020aaa8c((s32) func_020aaeb4());
    kind = other->kind;
    if (kind == 2) {
        func_020a99bc(func_020aaeb4(), 1);
        func_020a9920(func_020aaeb4());
        DS_FIELD_W(s32, func_020aaeb4(), 0x220, 0);
        DS_FIELD_W(s32, func_020aaeb4(), 0x21c, 0);
        temp_r6                                  = other->f2e;
        DS_FIELD_W(u8, func_020aaeb4(), 0x241, temp_r6);
        func_020a0418(func_020aaeb4(), GARRAY + (other->f2f * 8), 1);
        temp_r4 = DS_FIELD_R(s16, arg1, 0x30);
        if (temp_r4 < 0) {
            return;
        }
        func_020a042c(func_020aaeb4(), GARRAY + (temp_r4 * 8), 1);
        return;
    }
    if (kind == 3) {
        Vec3 position;
        func_020a99bc(func_020aaeb4(), 4);
        position = other->f30;
        global   = func_020aaeb4();
        if ((global + 0x264u) != ds_host_to_va(&position)) {
            DS_FIELD_W(s32, global, 0x264, position.x);
            DS_FIELD_W(s32, global, 0x268, position.y);
            DS_FIELD_W(s32, global, 0x26c, position.z);
        }
        return;
    }
    if (kind == 4) {
        func_020a99bc(func_020aaeb4(), 4);
        func_020a2064(func_020aaeb4(), DS_FIELD_R(u16, arg1, 0x2e));
        return;
    }
}
