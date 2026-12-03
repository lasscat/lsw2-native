/* Converted from lsw2-cpp (func_02075be0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02075be0.
 * The second parameter is passed by value (4 bytes), which is why the
 * prologue saves r0-r3 and the value is reloaded from [sp, #4].
 */
typedef struct {
    s32 v;} OneWord;

void func_02075be0(s32 a0, s32 a1) {
    s32 *e = (s32 *) ((u8 *) a0 + 0x100);
    s32 *p = (s32 *) a0;
    do {
        p[1] = 0;
        p += 2;
    } while (p < e);
    *(s32 *) ((u8 *) a0 + 0x100) = a1.v;
    *(s32 *) ((u8 *) a0 + 0x104) = 0;
}
