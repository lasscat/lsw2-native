/* Converted from lsw2-cpp (func_020bf250) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020bf250 (144 bytes).
 *
 * Virtual method (slot 1 of the table at 0x021011ec): scales the vector at
 * +0x54 of the second object by the fixed-point factor at +0x14 of the first.
 * The three products are rounded ((p + 0x800) >> 12) and written back in place.
 */
typedef struct {
    s32 x, y, z;} V3;

typedef struct {
    u8 pad[0x54];
    V3 v;} Target;

typedef struct {
    u8 pad[0x14];
    s32 scale;} Ctl;

void func_020bf250(ds_ptr self_va, ds_ptr t) {
    Ctl *self = (self_va != 0u) ? DS_PTR(Ctl, self_va) : NULL;
    s32 sc;
    s32 z, y, x;
    V3 v;
    sc  = self->scale;
    z   = (s32) (((s64) t->v.z * (s64) sc + 0x800) >> 12);
    y   = (s32) (((s64) t->v.y * (s64) sc + 0x800) >> 12);
    x   = (s32) (((s64) t->v.x * (s64) sc + 0x800) >> 12);
    v.x = x;
    v.y = y;
    v.z = z;
    if ((s32 *) ((u8 *) t + 0x54) != (s32 *) &v) {
        DS_FIELD_W(s32, t, 0x54, v.x);
        DS_FIELD_W(s32, t, 0x58, v.y);
        DS_FIELD_W(s32, t, 0x5c, v.z);
    }
}
