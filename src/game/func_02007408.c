/* Converted from lsw2-cpp (func_02007408) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

enum {
    ENT_FLAG_ACTIVE = 0x200,
    TURN_STEP       = 0xe38,
};

/* Rotate v in the x/z plane: x' = x*cos + z*sin, z' = z*cos - x*sin. */
static void vec_rot_y(ds_ptr v_va, u16 ang) {
    const s16 *table = DS_PTR(s16, DS_ADDR(data_020f88c4));
    s32 s = table[(ang >> 4) * 2];
    s32 c = table[(ang >> 4) * 2 + 1];
    s32 x = DS_FIELD_R(s32, v_va, 0);
    s32 z = DS_FIELD_R(s32, v_va, 8);
    s32 t = (s32) (((s64) z * s + 0x800) >> 12);
    s32 nx = (s32) (((s64) x * c + 0x800) >> 12);

    nx += t;
    t = (s32) (((s64) x * s + 0x800) >> 12);
    t = (s32) (((s64) z * c + 0x800) >> 12) - t;
    DS_FIELD_W(s32, v_va, 0, nx);
    DS_FIELD_W(s32, v_va, 8, t);
}

// Movement step (sibling of func_020075ec, which it delegates to when
// func_020aae08 reports mode 9). func_0204a590 fills a copy of the heading
// at 0xca; with no result and arg1 == 0 nothing happens. On a result, flag
// 0x200 is cleared, heading + func_0204a5bc offset goes to 0x6b4, and the
// slot 0x3c distance (zero sets 0x200 again) is turned into the offset
// {k, k, dist} rotated about Y by that angle and passed with arg2 to
// func_02017ee4. func_02018210 is always called last with the 0x6b4 angle.
void func_02007408(ds_ptr self_va, s32 arg1, s32 arg2) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr a_va = ds_stack_alloc(sizeof(u16));
    ds_ptr delta_va = ds_stack_alloc(sizeof(u16));
    ds_ptr r_va = ds_stack_alloc(sizeof(s32));
    ds_ptr v_va = ds_stack_alloc(sizeof(Vec3));
    u16 a, sum, delta;
    u8 ok;
    s32 r;

    if (func_020aae08((s32) game_camera_get(), DS_FIELD_R(u8, self_va, 0x5da)) == 9) {
        func_020075ec(self_va);
        ds_stack_restore(mark);
        return;
    }
    a = DS_FIELD_R(u16, self_va, 0xca);
    DS_FIELD_W(u16, a_va, 0, a);
    ok = func_0204a590(self_va + 0x5ce, a_va);
    a = DS_FIELD_R(u16, a_va, 0);
    if (ok == 0 && arg1 == 0) {
        ds_stack_restore(mark);
        return;
    }
    if (ok != 0) {
        DS_FIELD_W(u32, self_va, 8, DS_FIELD_R(u32, self_va, 8) & ~(u32) ENT_FLAG_ACTIVE);
        func_0204a5bc(delta_va, self_va + 0x5ce);
        delta = DS_FIELD_R(u16, delta_va, 0);
        sum = (u16) (delta + a);
        DS_FIELD_W(u16, self_va, 0x6b4, sum);
        DS_VCALL(self_va, 0x3cu, void (*)(ds_ptr, ds_ptr, u16),
                 r_va, self_va, DS_FIELD_R(u16, self_va, 0x182));
        r = DS_FIELD_R(s32, r_va, 0);
        if (r == 0) {
            DS_FIELD_W(u32, self_va, 8, DS_FIELD_R(u32, self_va, 8) | (u32) ENT_FLAG_ACTIVE);
        } else {
            s32 k = DS_GLOBAL(s32, data_020ff9a8);
            DS_FIELD_W(s32, v_va, 0, k);
            DS_FIELD_W(s32, v_va, 4, k);
            DS_FIELD_W(s32, v_va, 8, r);
            vec_rot_y(v_va, DS_FIELD_R(u16, self_va, 0x6b4));
            func_02017ee4(self_va, v_va, arg2);
        }
    } else {
        DS_FIELD_W(u32, self_va, 8, DS_FIELD_R(u32, self_va, 8) | (u32) ENT_FLAG_ACTIVE);
    }
    func_02018210(self_va, DS_FIELD_R(u16, self_va, 0x6b4), TURN_STEP);
    ds_stack_restore(mark);
}
