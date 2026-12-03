/* Converted from lsw2-cpp (func_02064f7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02064f7c (20 bytes).
 * Names and types are inferred from the binary.
 */
typedef struct {
    unsigned char unknown_00[0x0d];
    unsigned char counter;} CounterObject;

u8 func_02064f7c(ds_ptr object_va) {
    CounterObject *object = (object_va != 0u) ? DS_PTR(CounterObject, object_va) : NULL;
    return --object->counter;
}
