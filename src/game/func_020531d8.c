/* Converted from lsw2-cpp (func_020531d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020531d8 (36 bytes).
 * Names and types are inferred from the binary.
 */
typedef struct {
    u32 words[14];} TableEntry;
extern TableEntry data_02101bb8[][4];
ds_ptr func_020531d8(ds_ptr indices_va) {
    s32 *indices = (indices_va != 0u) ? DS_PTR(s32, indices_va) : NULL;
    return &data_02101bb8[indices[0]][indices[1]];
}
