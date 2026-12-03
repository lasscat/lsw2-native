/* Converted from lsw2-cpp (func_020b8f70) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020b8f70 (52 bytes).
 * Names and types are inferred from the binary.
 */
typedef struct {
    s32 a;
    s32 b;
    s32 c;} S0;

void func_020b8f70(s32 arg0, s32 arg1) {
    S0 sp4;

    func_020b8ecc(&sp4);
    func_020b8fa4(arg0, sp4, arg1);
}
