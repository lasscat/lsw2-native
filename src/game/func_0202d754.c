/* Converted from lsw2-cpp (func_0202d754) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0202d754 (60 bytes).
 * Names and types are inferred from the binary.
 */
/* Copy a reference and link it into the same object's chain, or clear both links. */
void func_0202d754(ds_ptr reference, ds_ptr source_reference_va) {
    s8 *source_reference = (source_reference_va != 0u) ? DS_PTR(s8, source_reference_va) : NULL;
    s8 *object_link;

    object_link = *source_reference;
    if (object_link != 0) {
        object_link -= 4;
    }
    if (object_link != 0) {
        object_link += 4;
    }
    if (object_link != 0) {
        DS_FIELD_W(ds_ptr, reference, 0, object_link);
        DS_FIELD_W(ds_ptr, reference, 4, DS_FIELD_R(ds_ptr, object_link, 0));
        DS_FIELD_W(ds_ptr, object_link, 0, reference);
    } else {
        DS_FIELD_W(ds_ptr, reference, 0, NULL);
        DS_FIELD_W(ds_ptr, reference, 4, NULL);
    }
}
