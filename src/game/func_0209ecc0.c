/* Converted from lsw2-cpp (func_0209ecc0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} Fx;
static inline Fx dist_sq(s32 dx, s32 dz) {
    Fx r;
    r.v = (s32) (((s64) dx * dx + 0x800) >> 12) + (s32) (((s64) dz * dz + 0x800) >> 12);
    return r;
}

enum { EFFECT_COUNT = 5 };
enum { TYPE_FIRST = 0x54, TYPE_LAST = 0x63 };
enum { NEAR_DIST = 0x58000 };               /* 88.0 in fx32 */
enum { FX32_TWO = 0x2000 };                 /* 2.0 in fx32 */
enum { POS_X_OFFSET = 0x7F000, POS_Z_OFFSET = 0x54000 }; /* 127.0, 84.0 fx32 */

/* DS layout offsets (all values below are 32-bit ds_ptr):
 * Owner: eff[5] @0x18 (4 bytes each), cur[5] @0x2d.
 * World table: pointer selected by byte @data_021027f8+0x2a, each entry 4 bytes.
 * World: x @0xb0, z @0xb8, slots[32] @0x6f8 (8 bytes each), count @0x7fc.
 * Slot: actor ds_ptr @+0.
 * Actor: kind u16 @0x0c, x @0xb0, z @0xb8, type u8 @0x6bb.
 * Effect: flags @0x08, pos_x @0x4c, pos_z @0x50.
 */

/* Walks the world's actor slots and gives each of the EFFECT_COUNT effects to one actor of kind 1 or 2 with a
   type in TYPE_FIRST..TYPE_LAST that lies closer than NEAR_DIST to the world position (x/z plane). The effect
   data is reloaded when the type changes, flag bit 0 is set and the effect position becomes half the x/z
   offset plus a fixed offset. Effects left over get flag bit 0 cleared. */
void func_0209ecc0(ds_ptr self_va) {
    ds_ptr world = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358),
                    (u32)DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a) * 4u);
    u32 n = 0;
    u32 i;
    s32 dz, dx;

    for (i = 0; n < EFFECT_COUNT && i < DS_FIELD_R(u32, world, 0x7fc); i++) {
        ds_ptr obj = DS_FIELD_R(ds_ptr, world, 0x6f8u + (u32)i * 8u);
        if (obj != 0 && (u32)(DS_FIELD_R(u16, obj, 0x0c) - 1) <= 1u &&
            DS_FIELD_R(u8, obj, 0x6bb) >= TYPE_FIRST &&
            DS_FIELD_R(u8, obj, 0x6bb) <= TYPE_LAST) {
            s32 d;
            dz = DS_FIELD_R(s32, obj, 0xb8) - DS_FIELD_R(s32, world, 0xb8);
            dx = DS_FIELD_R(s32, obj, 0xb0) - DS_FIELD_R(s32, world, 0xb0);
            d  = dist_sq(dx, dz).v;
            if (FX_Sqrt(d) < NEAR_DIST) {
                u32 sub = (u32)(DS_FIELD_R(u8, obj, 0x6bb) - TYPE_FIRST);
                ds_ptr eff = DS_FIELD_R(ds_ptr, self_va, 0x18u + n * 4u);

                if (DS_FIELD_R(u8, self_va, 0x2du + n) != sub) {
                    /* literal at 0x194 is 0x020f7806 = data_020f7804 + 2. */
                    clearDataAndInstructionCache(eff, DS_ADDR(data_020f7804) + 2u + sub * 6u);
                    DS_FIELD_W(u8, self_va, 0x2du + n, (u8)sub);
                }
                DS_FIELD_W(u32, eff, 0x08, DS_FIELD_R(u32, eff, 0x08) | 1u);
                {
                    s32 half_dz = FX_Div(dz, FX32_TWO);
                    s32 half_dx = FX_Div(dx, FX32_TWO);
                    s32 z       = half_dz + POS_Z_OFFSET;
                    s32 x       = half_dx + POS_X_OFFSET;

                    /* ARM stores each word once: str r1,[eff,#0x4c], str r2,[eff,#0x50]. */
                    DS_FIELD_W(s32, eff, 0x4c, x);
                    DS_FIELD_W(s32, eff, 0x50, z);
                }
                n++;
            }
        }
    }
    if (n >= EFFECT_COUNT) {
        return;
    }
    do {
        ds_ptr eff = DS_FIELD_R(ds_ptr, self_va, 0x18u + n * 4u);
        DS_FIELD_W(u32, eff, 0x08, DS_FIELD_R(u32, eff, 0x08) & ~1u);
        n++;
    } while (n < EFFECT_COUNT);
}
