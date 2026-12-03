/* Converted from lsw2-cpp (func_0202d790) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0202d790 (48 bytes).
 * Names and types are inferred from the binary.
 */
/* Link this reference into the chain at object+4, or clear its two links. */
void func_0202d790(ds_ptr reference, ds_ptr object) {
    if (object != NULL) {
        object += 4;
    }
    if (object != NULL) {
        *(void **) reference                = object;
        *(void **) ((char *) reference + 4) = *(void **) object;
        *(void **) object                   = reference;
    } else {
        *(void **) reference                = NULL;
        *(void **) ((char *) reference + 4) = NULL;
    }
}
