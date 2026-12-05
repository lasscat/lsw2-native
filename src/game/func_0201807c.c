/* Converted from lsw2-cpp (func_0201807c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0201807c (160 bytes).
 *
 * Computes the 16 bit angle (yaw) between two objects: the difference of the
 * two positions is taken component wise, optionally reversed, and the x/z
 * components are handed to the fixed point arc-tangent (func_020985d8).
 *
 * The statement order (z, y, x) and the volatile copy of the two components
 * are what the original code generation shows.
 */
typedef struct {
    s32 x;
    s32 y;
    s32 z;} V3;

typedef struct {
    s32 x;
    s32 z;} XZ;

void func_0201807c(s32 out, s32 a, ds_ptr b, s32 flag) {
    V3 d;
    V3 t;
    volatile XZ q;
    s32 v0;
    s32 v1;
    s32 v2;

    v2  = DS_FIELD_R(s32, b, 8) - DS_FIELD_R(s32, a, 0xb8);
    v1  = DS_FIELD_R(s32, b, 4) - DS_FIELD_R(s32, a, 0xb4);
    v0  = DS_FIELD_R(s32, b, 0) - DS_FIELD_R(s32, a, 0xb0);
    d.x = v0;
    d.y = v1;
    d.z = v2;
    if (flag) {
        v2  = DS_FIELD_R(s32, a, 0xb8) - DS_FIELD_R(s32, b, 8);
        v1  = DS_FIELD_R(s32, a, 0xb4) - DS_FIELD_R(s32, b, 4);
        v0  = DS_FIELD_R(s32, a, 0xb0) - DS_FIELD_R(s32, b, 0);
        t.x = v0;
        t.y = v1;
        t.z = v2;
        if ((s32 *) &d != (s32 *) &t) {
            d.x = v0;
            d.y = v1;
            d.z = v2;
        }
    }
    q.z            = d.z;
    q.x            = d.x;
    DS_FIELD_W(s16, out, 0, func_020985d8(d.x, d.z));
}
