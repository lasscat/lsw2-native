/* Converted from lsw2-cpp (func_0202d790) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0202d790 (48 bytes).
 * Names and types are inferred from the binary.
 */
/* Link this reference into the chain at object+4, or clear its two links. */
void func_0202d790(ds_ptr reference, ds_ptr object) {
    u32 next;
    if (object != 0u) {
        object += 4u;
    }
    if (object != 0u) {
        DS_FIELD_W(u32, reference, 0x0u, object);
        next = DS_FIELD_R(u32, object, 0x0u);
        DS_FIELD_W(u32, reference, 0x4u, next);
        DS_FIELD_W(u32, object, 0x0u, reference);
    } else {
        DS_FIELD_W(u32, reference, 0x0u, 0u);
        DS_FIELD_W(u32, reference, 0x4u, 0u);
    }
}
