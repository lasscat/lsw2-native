/* Converted from lsw2-cpp (func_0207b49c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0207b49c (164 bytes).
 *
 * The object holds a moving index at +0x30, a direction/state word at +0x34 and
 * a "last position" word at +0x3c; +0x40 is an upper bound for the index.
 *   arg1 == -1 : step back (index -1, state -42), then update the display.
 *   arg1 ==  1 : step forward (index +1, state +42), then update the display.
 * Any other argument (or a state word that is already non-zero) is handled by
 * the first branch: the absolute value of the state word decides whether the
 * argument is stored at +0x3c.
 */

typedef struct {
    u8 pad00[0x30];
    s32 f30;
    s32 f34;
    u8 pad38[4];
    s32 f3c;
    s32 f40;} Unk_0207b49c;

void func_0207b49c(ds_ptr p_va, s32 a) {
    Unk_0207b49c *p = DS_PTR(Unk_0207b49c, p_va);
    s32 v;
    v = p->f34;
    if (v != 0) {
        if (v < 0) {
            v = -v;
        }
        if (v < 0x15) {
            p->f3c = a;
        }
        return;
    }
    if (a == -1) {
        if (p->f30 > 0) {
            p->f30 = p->f30 - 1;
            p->f34 = -42;
            func_0207b420(p_va, p->f30);
        }
    } else if (a == 1) {
        if (p->f30 + 4 < p->f40) {
            p->f30 = p->f30 + 1;
            p->f34 = 42;
            func_0207b420(p_va, p->f30 + 3);
        }
    }
    DS_FIELD_W(u8, DS_ADDR(data_02104d90), 0x50, (u8)p->f30);
}
