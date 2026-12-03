/* Converted from lsw2-cpp (func_02029068) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02029068 (120 bytes).
 *
 * Yaw angle from an object to a position: the object position (+0xb0) is
 * subtracted component wise from the target position and the x/z difference
 * is handed to the fixed point arc-tangent (func_020985d8). A null object
 * yields angle 0. The result goes through a halfword scratch slot.
 *
 * The difference vector and its x/z copies live in one stack aggregate of
 * single-field members, so the stores stay as in the original code.
 */
typedef struct {
    s32 v;} Fx;

typedef struct {
    Fx qx;
    Fx qz;
    Fx dx;
    Fx dy;
    Fx dz;} Loc;

typedef struct {
    s32 x;
    s32 y;
    s32 z;} V3;

void func_02029068(ds_ptr out_va, s32 a, ds_ptr b_va) {
    u16 *out = (out_va != 0u) ? DS_PTR(u16, out_va) : NULL;
    V3 *b = (b_va != 0u) ? DS_PTR(V3, b_va) : NULL;
    u16 sp2;
    u16 sp0;
    u16 *p;
    Loc l;
    s32 v0;
    s32 v1;
    s32 v2;

    if (a != 0) {
        v2     = b->z - DS_FIELD_R(s32, a, 0xb8);
        l.qz.v = v2;
        v1     = b->y - DS_FIELD_R(s32, a, 0xb4);
        l.dy.v = v1;
        v0     = b->x - DS_FIELD_R(s32, a, 0xb0);
        l.dx.v = v0;
        l.dy.v = v1;
        l.dz.v = v2;
        l.qz   = l.dz;
        l.qx   = l.dx;
        sp2    = func_020985d8(l.dx.v, l.dz.v);
        p      = &sp2;
    } else {
        sp0 = 0;
        p   = &sp0;
    }
    *out = *p;
}
