/* Converted from lsw2-cpp (func_020b8ecc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020b8ecc (56 bytes).
 * Names and types are inferred from the binary.
 */

typedef struct {
    s32 a;
    s32 b;
    s32 c;} S0;

void func_020b8ecc(ds_ptr arg0) {
    S0 sp0;

    func_0205e624((s8 *) &sp0, 0, 0xC);
    DS_FIELD_W(s8, &sp0, 0, 7);
    *(S0 *) arg0             = sp0;
}
