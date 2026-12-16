/* Converted from lsw2-cpp (func_02057548) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} UnkAngle;

typedef struct {
    s32 v;} UnkFlag;

typedef struct {
    UnkAngle angle;
    UnkAngle newAngle;
    UnkFlag flag;
    UnkFlag newFlag;} UnkRot;

typedef struct {
    u16 deg;
    u8 flag;} UnkRotInput;

void func_02057548(s32 arg0, ds_ptr arg1_va) {
    UnkRotInput *arg1 = (arg1_va != 0u) ? DS_PTR(UnkRotInput, arg1_va) : NULL;
    UnkRot rot;
    ds_ptr global;

    rot.newAngle.v                       = (arg1->deg << 16) / 360;
    rot.newFlag.v                        = arg1->flag;
    rot.flag                             = rot.newFlag;
    rot.angle                            = rot.newAngle;
    global                               = game_camera_get();
    DS_FIELD_W(UnkAngle, global, 0x27a, rot.angle);
    DS_FIELD_W(UnkFlag, global, 0x27c, rot.flag);
}
