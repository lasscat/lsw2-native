/* Converted from lsw2-cpp (func_020a0370) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Update the manager's entity pointer and cached three-word region, process its
 * prior node, then create a node from entity+0xB0 and copy the manager's 0x2BC
 * vector into it. */
void game_camera_set_target(ds_ptr manager, ds_ptr entity) {
    ds_ptr newNode;
    ds_ptr temp_r1;
    ds_ptr newNodeVector;

    temp_r1                            = (u32)entity + 0xB0;
    DS_FIELD_W(ds_ptr, manager, 0x1D0, entity);
    if (((u32)manager + 0x1D8) != temp_r1) {
        DS_FIELD_W(s32, manager, 0x1D8, (s32) DS_FIELD_R(s32, temp_r1, 0));
        DS_FIELD_W(s32, manager, 0x1DC, (s32) DS_FIELD_R(s32, temp_r1, 4));
        DS_FIELD_W(s32, manager, 0x1E0, (s32) DS_FIELD_R(s32, temp_r1, 8));
    }
    temp_r1 = DS_FIELD_R(ds_ptr, manager, 0x1D4);
    if (temp_r1 != 0) {
        func_020aa7c0(manager, temp_r1);
    }
    newNode                            = func_020aa8f0(manager, entity + 0xB0, 6, 0, 0xFF, 0);
    newNodeVector                      = (u32)newNode + 0x10;
    DS_FIELD_W(ds_ptr, manager, 0x1D4, newNode);
    if (newNodeVector == ((u32)manager + 0x2BC)) {
        return;
    }
    DS_FIELD_W(s32, newNodeVector, 0, (s32) DS_FIELD_R(s32, manager, 0x2BC));
    DS_FIELD_W(s32, newNodeVector, 4, (s32) DS_FIELD_R(s32, manager, 0x2C0));
    DS_FIELD_W(s32, newNodeVector, 8, (s32) DS_FIELD_R(s32, manager, 0x2C4));
}
