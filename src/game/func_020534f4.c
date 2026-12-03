/* Converted from lsw2-cpp (func_020534f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020534f4 (72 bytes).
 *
 * The fourth argument is a single halfword struct that is passed by value
 * in r3.  The original code hands the same struct on to func_0205357c (which
 * takes it by value too), so the incoming halfword is reloaded from its
 * argument home slot with an unsigned halfword load, written back as a
 * halfword into the outgoing argument area and reloaded as a word for r1.
 */
typedef struct {
    u16 v;} HalfWord;

void func_020534f4(ds_ptr self, s32 a, s32 b, u16 h) {
    DS_FIELD_W(s32, self, 0, a);
    DS_FIELD_W(s32, self, 4, b);
    func_0205357c(self, h);
    func_020535a8(self);
    func_020536a8(self, 1);
}
