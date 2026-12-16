/* Converted from lsw2-cpp (func_0201cc30) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201cc30(ds_ptr obj_va, ds_ptr owner_va) {
    u8 slot = DS_FIELD_R(u8, owner_va, 0x5DA);
    ds_ptr eng = game_camera_get();
    ds_ptr g68 = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68);
    ds_ptr sh  = DS_FIELD_R(ds_ptr, g68, 0x38C);
    ds_ptr existing = DS_FIELD_R(ds_ptr, DS_ADDR(data_02101b24), (u32)slot << 2);
    u8 t;

    if (obj_va == existing) {
        return;
    }
    t = DS_FIELD_R(u8, obj_va, 0x1D3);
    if (t != 0) {
        ds_ptr s4 = DS_FIELD_R(ds_ptr, sh, 4);
        ds_ptr anims = DS_FIELD_R(ds_ptr, s4, 0x38);
        func_020a0418(eng, anims + ((u32)(t - 1) << 3), 1);
    } else {
        t = DS_FIELD_R(u8, obj_va, 0x1D4);
        if (t != 0) {
            ds_ptr s4 = DS_FIELD_R(ds_ptr, sh, 4);
            ds_ptr anims = DS_FIELD_R(ds_ptr, s4, 0x38);
            func_020a0418(eng, anims + ((u32)(t - 1) << 3), 0);
        }
    }
    t = DS_FIELD_R(u8, obj_va, 0x1D5);
    if (t != 0) {
        ds_ptr mark = ds_stack_mark();
        ds_ptr v = ds_stack_alloc(sizeof(ds_vec3));
        DS_FIELD_W(s32, v, 0, 0);
        DS_FIELD_W(s32, v, 4, (u32)(t - 1) << 12);
        DS_FIELD_W(s32, v, 8, 0);
        func_020a98f8(eng, v);
        ds_stack_restore(mark);
    }
    t = DS_FIELD_R(u8, obj_va, 0x1D1);
    if (t != 0) {
        func_020a95d4(eng, (s8)(t - 1), 0x1E);
    }
    t = DS_FIELD_R(u8, obj_va, 0x1D2);
    if (t != 0) {
        ds_ptr g68_2 = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68);
        ds_ptr sh_2  = DS_FIELD_R(ds_ptr, g68_2, 0x38C);
        ds_ptr s4_2  = DS_FIELD_R(ds_ptr, sh_2, 4);
        func_020675d8(s4_2 + 0x28, t);
    }
    DS_FIELD_W(ds_ptr, DS_ADDR(data_02101b24), (u32)slot << 2, obj_va);
}
