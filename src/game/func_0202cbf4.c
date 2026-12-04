/* Converted from lsw2-cpp (func_0202cbf4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0202cbf4 (32 bytes).
 * Names and types are inferred from the binary.
 */
typedef struct {
    s32 words[5];} TableEntry;
void func_0202cbf4(ds_ptr destination_va, ds_ptr object) {
    s32 *destination = (destination_va != 0u) ? DS_PTR(s32, destination_va) : NULL;
    *destination = DS_PTR(TableEntry, DS_ADDR(data_020fdc60))[DS_FIELD_R(u8, object, 8)].words[1];
}
