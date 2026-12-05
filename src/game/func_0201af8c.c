/* Converted from lsw2-cpp (func_0201af8c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0201af8c (240 bytes).
 *
 * Advances the key/touch state machine: the timer at self+0x18 is decremented
 * and, when it expires, the next entry of the table at self+0x20 is decoded.
 * self+0x08 is a bit field (0x40 = "changed", 0x10000 = "finished"), the
 * counters are bytes at 0x18..0x1b and the entry count is the half word at
 * +6 of the table entry.
 */

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    u8 f18;
    u8 f19;
    u8 f1a;
    u8 f1b;
    u16 f1c;
    u16 f1e;
    ds_ptr f20;
    s32 f24;
    s32 f28;} Self;

void func_0201af8c(ds_ptr self) {
    Self *s = DS_PTR(Self, self);
    ds_ptr q;

    s->f18--;
    if (s->f18 != 0) {
        return;
    }
    if (s->f1e == 0xffff) {
        s->f1b++;
        q = func_0205ab44(DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, self, 0x20), 2));
        if (s->f1b >= DS_FIELD_R(u16, q, 6)) {
            s->f1b = 0;
            s->f08 |= 0x10000;
        }
        if ((DS_FIELD_R(u16, q, 6) - 1) == s->f1b || DS_FIELD_R(u16, q, 6) == 1) {
            s->f08 |= 0x10000;
        }
        s->f18 = s->f19;
        if (s->f1a == s->f1b) {
            return;
        }
        s->f08 |= 0x40;
    } else {
        if ((s->f08 & 0x10000) == 0x10000) {
            return;
        }
        s->f24++;
        func_0201b07c(self);
        if (s->f1a != s->f1b) {
            s->f08 |= 0x40;
        }
    }
}
