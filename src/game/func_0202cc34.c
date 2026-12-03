/* Converted from lsw2-cpp (func_0202cc34) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0202cc34 (76 bytes).
 * Names and types are inferred from the binary.
 */
typedef struct {
    u8 value;
    u8 weight;} Pick;

/* Picks an entry from a table of {value, weight} pairs using a random
 * number in [0, 99] as the selector. */
u8 func_0202cc34(s32 object, ds_ptr table_va) {
    Pick *table = (table_va != 0u) ? DS_PTR(Pick, table_va) : NULL;
    u32 remaining = func_02062a7c(0, 99);
    u32 i         = 0;
    while (remaining >= table[i].weight) {
        remaining -= table[i].weight;
        i++;
    }
    return table[i].value;
}
