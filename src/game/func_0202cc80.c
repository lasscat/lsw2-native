/* Converted from lsw2-cpp (func_0202cc80) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0202cc80 (32 bytes).
 * Names and types are inferred from the binary.
 */
typedef struct {
    u32 unknown;
    s32 data;
    u8 pad;
    u8 value;} Object;
void func_0202cc80(ds_ptr object_va) {
    Object *object = (object_va != 0u) ? DS_PTR(Object, object_va) : NULL;
    object->value = func_0202cca0(object);
    func_02004b78(object->data, (u8) object->value);
}
