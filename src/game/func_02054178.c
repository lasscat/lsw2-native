/* Converted from lsw2-cpp (func_02054178) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02054178 (28 bytes).
 * Names and types are inferred from the binary.
 */
typedef struct {
    unsigned short x;
    unsigned short y;} PackedCoordinates;

typedef struct {
    int x;
    int y;} FixedCoordinates;

void func_02054178(ds_ptr destination_va, ds_ptr source_va) {
    FixedCoordinates *destination = (destination_va != 0u) ? DS_PTR(FixedCoordinates, destination_va) : NULL;
    PackedCoordinates *source = (source_va != 0u) ? DS_PTR(PackedCoordinates, source_va) : NULL;
    unsigned int x = source->x;
    unsigned int y = source->y;

    destination->x = x << 12;
    destination->y = y << 12;
}
