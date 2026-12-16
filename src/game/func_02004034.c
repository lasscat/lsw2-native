/* Converted from lsw2-cpp (func_02004034) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "ds_debug.h"
#include "game_protos.h"

enum {
    FX_SHIFT     = 12,
    FX_FRAC_MASK = 0xfff,
    FAR_DIST     = 300,
};

/* Per-frame update: refreshes the 0xa/0xb states via func_0200c848/func_0200c834,
 * calls virtual slot 0x44, ticks the +0x6f2/+0x6be/+0x6bf byte timers (func_0200b998
 * when +0x6be reaches 0), calls virtual slot 0x40 with 0 when func_0204fa30(+0x40)
 * returns 5 and flags & 0x802 is clear, and, when h1a8 bit 0x2000 is set, sets flags
 * bit 2 if no table object is within FAR_DIST whole units.
 *
 * Distance is computed inline from the two actors' 20.12 fixed-point positions:
 * each delta is truncated toward zero (asr #12 after masking) before squaring.
 */
void game_actor_update_character(ds_ptr o, s32 arg1, ...) {
    if ((DS_FIELD_R(u32, o, 8) & 0x20000u) == 0x20000u) {
        func_0202c218((ds_ptr) ((u32) o + 0x5e0u));
    }
    if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 0xb) != 0 ||
        game_save_is_extra_enabled(DS_ADDR(data_02104d90), 7) != 0 ||
        (DS_FIELD_R(u16, o, 0x1a8u) & 0x400u) != 0) {
        func_0200c848(o, 0xa);
    } else {
        game_actor_clear_slot_flag(o, 0xa);
    }
    if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), 0xa) != 0 ||
        (DS_FIELD_R(u16, o, 0x1a8u) & 0x800u) != 0) {
        func_0200c848(o, 0xb);
    } else {
        game_actor_clear_slot_flag(o, 0xb);
    }
    DS_VCALL(o, 0x44u, void (*)(ds_ptr), o);
    DS_FIELD_W(u8, o, 0x6c0u, 0);
    if (DS_FIELD_R(u16, o, 0x6eeu) != 0xfau && DS_FIELD_R(u8, o, 0x6f2u) == 0) {
        ds_ptr info = func_0208dad8(DS_FIELD_R(u16, o, 0x6eeu));
        if (DS_FIELD_R(u16, info, 0x20u) != 0xc9u &&
            func_020b9304(DS_FIELD_R(s32, o, 0x6e4u)) == 0 &&
            func_02062b10(DS_FIELD_R(u16, info, 0x22u)) == 0) {
            DS_FIELD_W(s32, o, 0x6e4u, game_audio_play_sfx(DS_FIELD_R(u16, info, 0x20u), 0));
            DS_FIELD_W(u8, o, 0x6f2u, (u8) DS_FIELD_R(u16, info, 0x24u));
        }
    }
    if (DS_FIELD_R(u8, o, 0x6f2u) != 0) {
        DS_FIELD_W(u8, o, 0x6f2u, DS_FIELD_R(u8, o, 0x6f2u) - 1u);
    }
    {
        u8 timer = DS_FIELD_R(u8, o, 0x6beu);
        if (timer != 0) {
            timer = (u8) (timer - 1u);
            DS_FIELD_W(u8, o, 0x6beu, timer);
            if (timer == 0) {
                func_0200b998((ds_ptr) ((u32) o + 0x69cu));
            }
        }
    }
    if (DS_FIELD_R(u8, o, 0x6bfu) != 0) {
        DS_FIELD_W(u8, o, 0x6bfu, DS_FIELD_R(u8, o, 0x6bfu) - 1u);
    }
    if (DS_FIELD_R(u8, o, 0x40u) != 0 &&
        func_0204fa30((ds_ptr) ((u32) o + 0x40u)) == 5 &&
        (DS_FIELD_R(u32, o, 8) & 0x802u) == 0 &&
        !(ds_debug_noclip() && ds_debug_is_active_player(o))) {
        DS_VCALL(o, 0x40u, void (*)(ds_ptr, s32), o, 0);
    }
    if ((DS_FIELD_R(u16, o, 0x1a8u) & 0x2000u) != 0) {
        s32 best = 0x7fffffff;
        u8 n = DS_PTR(u8, DS_ADDR(data_021027f8))[0x29];
        u32 i;

        for (i = 0; i < n; i++) {
            ds_ptr other = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4cu + (u32) i * 4u);
            if (other != 0u) {
                s32 dx = DS_FIELD_R(s32, other, 0xb0u) - DS_FIELD_R(s32, o, 0xb0u);
                s32 dy = DS_FIELD_R(s32, other, 0xb4u) - DS_FIELD_R(s32, o, 0xb4u);
                s32 dz = DS_FIELD_R(s32, other, 0xb8u) - DS_FIELD_R(s32, o, 0xb8u);
                s32 dist;

                dx = (dx < 0) ? ((dx + FX_FRAC_MASK) & ~FX_FRAC_MASK) : (dx & ~FX_FRAC_MASK);
                dy = (dy < 0) ? ((dy + FX_FRAC_MASK) & ~FX_FRAC_MASK) : (dy & ~FX_FRAC_MASK);
                dz = (dz < 0) ? ((dz + FX_FRAC_MASK) & ~FX_FRAC_MASK) : (dz & ~FX_FRAC_MASK);
                dx >>= FX_SHIFT;
                dy >>= FX_SHIFT;
                dz >>= FX_SHIFT;
                dist = (s32)((u32)dx * (u32)dx + (u32)dy * (u32)dy + (u32)dz * (u32)dz);
                if (dist < best) {
                    best = dist;
                }
            }
        }
        if (best > FAR_DIST * FAR_DIST) {
            DS_FIELD_W(u32, o, 8, DS_FIELD_R(u32, o, 8) | 2u);
        }
    }
    func_0200b9a8((ds_ptr) ((u32) o + 0x69cu));
    func_0200c28c(o, arg1);
}
