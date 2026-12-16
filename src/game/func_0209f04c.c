/* Converted from lsw2-cpp (func_0209f04c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* DS_GLOBAL(struct S_0209f04c_Data, data_021044a4) is the shared timer/state block: one-bit flags in byte 0. */
typedef struct S_0209f04c_Data {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;} S_0209f04c_Data;
typedef struct {
    u8 pad[0x28];
    s32 f28;
    s32 f2c;
    u8 f30;
    u8 pad2[0x37];
    ds_ptr f68[4];} S_0209f04c_Self;

void func_0209f04c(ds_ptr obj_va) {
    S_0209f04c_Self *obj = (obj_va != 0u) ? DS_PTR(S_0209f04c_Self, obj_va) : NULL;
    s32 i;
    ds_ptr a_va, b_va;
    s32 *a, *b;
    s32 dx, dy;
    for (i = 0; i < 4; i++) {
        game_sprite_set_frame(obj->f68[i], 0);
    }
    obj->f30 = 0;
    if (DS_GLOBAL(struct S_0209f04c_Data, data_021044a4).b2 == 0) {
        return;
    }
    a_va = ds_stack_alloc(8);
    b_va = ds_stack_alloc(8);
    a = DS_PTR(s32, a_va);
    b = DS_PTR(s32, b_va);
    a[0] = 0;
    a[1] = 0;
    b[0] = 0;
    b[1] = 0;
    if (game_touch_read_motion_samples(DS_ADDR(data_021044a4), a_va, b_va) == 0) {
        return;
    }
    obj->f30 = 1;
    dx       = a[0] - b[0];
    dy       = a[1] - b[1];
    obj->f28 = dx;
    obj->f2c = dy;
    if (obj->f28 < 0) {
        game_sprite_set_frame(obj->f68[3], 1);
    }
    if (obj->f28 > 0) {
        game_sprite_set_frame(obj->f68[2], 1);
    }
    if (obj->f2c > 0) {
        game_sprite_set_frame(obj->f68[0], 1);
    }
    if (obj->f2c < 0) {
        game_sprite_set_frame(obj->f68[1], 1);
    }
}
