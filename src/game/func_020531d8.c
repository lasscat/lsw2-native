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
    /* ARM: r3 = base + indices[0]*0xe0; r0 = r3 + indices[1]*0x38.
     * TableEntry is 0x38 bytes (14 words), four per 0xe0-byte row. */
    return DS_ADDR(data_02101bb8)
         + (u32)indices[0] * (u32)(4u * sizeof(TableEntry))
         + (u32)indices[1] * (u32)sizeof(TableEntry);
}
