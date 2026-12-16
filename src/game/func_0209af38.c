/* Converted from lsw2-cpp (func_0209af38) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209af38 (0x180 bytes).
 *
 * Camera / culling update.  The four objects held by the array at 0xac are
 * notified first, then the flags byte of the global DS_GLOBAL(Viewport, data_021044a4) selects one
 * of two behaviours:
 *
 *   bit 4: the viewport limits are taken from the global, the squared
 *          distance to the camera centre is computed in 20.4 fixed point and
 *          the object is flagged when that distance is below the threshold.
 *   bit 2: the horizontal / vertical limits are compared with the current
 *          viewport, the objects on the wrong side are notified and the
 *          resulting pair is handed to func_020a0eb0.
 *
 * The two stack slots written in the first branch are volatile locals: they
 * are dead after the call, but the original code still stores them.
 */

/* The global viewport description; byte 0 holds the mode flags. */
typedef struct {
    struct {
        u8 bit0 : 1;
        u8 bit1 : 1;
        u8 bit2 : 1;
        u8 bit3 : 1;
        u8 bit4 : 1;
        u8 bit5 : 1;
        u8 bit6 : 1;
        u8 bit7 : 1;
    } flags;
    u8 pad[0x29];
    u16 limit_x;
    u16 limit_y;
} Viewport;

/* The updated object: four culling targets plus the viewport of the camera. */
typedef struct {
    u8 pad[0xac];
    ds_ptr targets[4];
    u8 pad2[4];
    s32 view_x;
    s32 view_y;
    u8 visible;
} Object;

void func_0209af38(ds_ptr self_va) {
    ds_ptr vp = DS_ADDR(data_021044a4);
    ds_ptr mark = ds_stack_mark();
    s32 i, dx_sq, dy_sq, dist_sq;
    volatile s32 scratch[2];

    for (i = 0; i < 4; ++i) {
        game_sprite_set_frame(DS_FIELD_R(ds_ptr, self_va, 0xacu + (u32) i * 4u), 0);
    }

    if (((DS_FIELD_R(u8, vp, 0u) << 27u) >> 31u) != 0u) {
        DS_FIELD_W(s32, self_va, 0xc0u, (s32) DS_FIELD_R(u16, vp, 0x2au) << 12);
        DS_FIELD_W(s32, self_va, 0xc4u, (s32) DS_FIELD_R(u16, vp, 0x2cu) << 12);
        dx_sq = 0xa4000 - DS_FIELD_R(s32, self_va, 0xc0u);
        dy_sq = 0x4d000 - DS_FIELD_R(s32, self_va, 0xc4u);
        dist_sq = (s32) (((s64) dx_sq * dx_sq + 0x800) >> 12) +
                  (s32) (((s64) dy_sq * dy_sq + 0x800) >> 12);
        scratch[0] = dist_sq;
        scratch[1] = dist_sq;
        if (FX_Sqrt(dist_sq) < 0x30000) {
            DS_FIELD_W(u8, self_va, 0xc8u, 1u);
        }
        /* No explicit return here: the first branch falls through to the
         * single shared epilogue, exactly as the baseline source did. */
    } else if (((DS_FIELD_R(u8, vp, 0u) << 29u) >> 31u) != 0u) {
        ds_ptr limits_va = ds_stack_alloc(8u);
        s32 limit_y, limit_x, diff_y, diff_x;
        ds_ptr a;

        /* This is the ONLY explicit return in the frozen source (ARM
         * addeq/popeq when visible == 0). */
        if (DS_FIELD_R(u8, self_va, 0xc8u) == 0) {
            ds_stack_restore(mark);
            return;
        }
        limit_y = (s32) DS_FIELD_R(u16, vp, 0x2cu) << 12;
        limit_x = (s32) DS_FIELD_R(u16, vp, 0x2au) << 12;
        if (limit_y >= 0x7d000) {
            limit_y = 0x7d000;
        } else if (limit_y <= 0x1d000) {
            limit_y = 0x1d000;
        }
        diff_y = limit_y - DS_FIELD_R(s32, self_va, 0xc4u);
        diff_x = limit_x - DS_FIELD_R(s32, self_va, 0xc0u);
        if (diff_x > 0) {
            game_sprite_set_frame(DS_FIELD_R(ds_ptr, self_va, 0xb8u), 1);
        }
        if (diff_x < 0) {
            game_sprite_set_frame(DS_FIELD_R(ds_ptr, self_va, 0xb0u), 1);
        }
        if (diff_y < 0) {
            game_sprite_set_frame(DS_FIELD_R(ds_ptr, self_va, 0xacu), 1);
        }
        if (diff_y > 0) {
            game_sprite_set_frame(DS_FIELD_R(ds_ptr, self_va, 0xb4u), 1);
        }
        DS_FIELD_W(s32, limits_va, 0u, diff_x);
        DS_FIELD_W(s32, limits_va, 4u, diff_y);
        a = game_camera_get();
        func_020a0eb0(a, limits_va);
    } else {
        DS_FIELD_W(u8, self_va, 0xc8u, 0u);
    }
    ds_stack_restore(mark);
}
