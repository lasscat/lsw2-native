/* Converted from lsw2-cpp (func_02091a78) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Local C11 lowering of the C++ Vec3 value type (no virtuals, no vtable). */
typedef struct Vec3 {
    s32 x, y, z;
} Vec3;

/* C++ exception (docs/exceptions.md, constructors/operator new): the binary shows the game's operator new
 * (func_0205e80c) followed by a constructor call (func_020bbfe8) behind the null check. Spelled out with
 * plain names; Node has no virtuals, so no vtable/RTTI/.ctor/.init/.data is emitted (.text only).
 * Plain-name ROM functions; the C++ new/constructor sequence is spelled out as the calls it compiles to.
 */
void game_party_spawn_slot_effect(ds_ptr arg0, ds_ptr p_va) {
    ds_ptr n;
    Vec3 v;
    s32 nx;

    (void)arg0;
    n = func_0205e80c(0x3a0u, 3u, 4);
    if (n != 0u) {
        n = func_020bbfe8(n);
    }
    func_020bbeb0(n, func_0205ab44(0x5a9u));
    func_020bbf78(n, 0x5aa, func_0205ab58(0x5aau), 0);

    /* ldmib r5,{r0,r2} : p->y at +4, p->z at +8; ldr r3,[r5,#0] : p->x. */
    v.x = DS_FIELD_R(s32, p_va, 0x00u);
    v.y = DS_FIELD_R(s32, p_va, 0x04u) + 0x4000;
    v.z = DS_FIELD_R(s32, p_va, 0x08u);

    /* Conditional loads short-circuit like ARM cmp/ldreq; cmpeq; cmpeq. */
    nx = DS_FIELD_R(s32, n, 0x24u);
    if (nx != v.x ||
        DS_FIELD_R(s32, n, 0x28u) != v.y ||
        DS_FIELD_R(s32, n, 0x2cu) != v.z) {
        /* C++ operator= self-assignment check: &n->pos (DS addr) vs &v (host). */
        if (DS_FIELD_PTR(s32, n, 0x24u) != &v.x) {
            DS_FIELD_W(s32, n, 0x24u, v.x);
            DS_FIELD_W(s32, n, 0x28u, v.y);
            DS_FIELD_W(s32, n, 0x2cu, v.z);
        }
        DS_FIELD_W(u8, n, 0x45u, 1u);
    }
    func_020bc4cc(n, 1);
    DS_FIELD_W(u32, n, 0x384u, DS_FIELD_R(u32, n, 0x384u) | 0x80000000u);
}
