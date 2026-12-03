/* Converted from lsw2-cpp (func_02005428) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02005428 (48 bytes).
 * Names and types are inferred from the binary.
 */
/* Link this reference into the chain at object+4, or clear its two links. */
void func_02005428(ds_ptr reference, ds_ptr object) {
    ds_ptr object_link = object;
    if (object_link != 0u) {
        object_link += 4;
    }
    if (object_link != 0u) {
        DS_FIELD_W(ds_ptr, reference, 0, object_link);
        DS_FIELD_W(ds_ptr, reference, 4, DS_FIELD_R(ds_ptr, object_link, 0));
        DS_FIELD_W(ds_ptr, object_link, 0, reference);
    } else {
        DS_FIELD_W(ds_ptr, reference, 0, 0u);
        DS_FIELD_W(ds_ptr, reference, 4, 0u);
    }
}
