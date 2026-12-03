/* Converted from lsw2-cpp (func_0207567c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0207567c (28 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_0207567c(ds_ptr words_va, u32 bit_index) {
    unsigned int *words = (words_va != 0u) ? DS_PTR(unsigned int, words_va) : NULL;
    return (words[bit_index >> 5] & (1U << (bit_index & 31))) != 0;
}
