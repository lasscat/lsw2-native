/* Converted from lsw2-cpp (func_020374d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020374d8 (372 bytes).
 *
 * func_020374d8(obj) is a small state machine driven by the byte at
 * obj+0xd.  The switch has four table entries (0..3); case 3 shares the
 * default path, which only leaves the function.
 *
 * case 0: the manager pointer at obj->f4+0x148 is inspected twice.  The
 * first lookup yields the Q12 scaled value of *(u16 *)(manager->f8 + 4),
 * the second one the base at manager+0.  When the scaled value is more
 * than 0xa000 above the base the function returns, otherwise the state
 * byte becomes 1 and the timer at obj+0xe becomes 0x19.
 *
 * The original keeps the scaled value in a stack slot and reads it back
 * through its address, and it reloads the manager pointer for the second
 * lookup.  Both are reproduced with the volatile local and the volatile
 * pointer type below.
 */

/* Manager pointer of the object, re-read through a volatile access. */
#define MANAGER(o) (*(s32 *) ((s8 *) *(volatile s32 **) ((s8 *) (o) + 4) + 0x148))

void func_020374d8(ds_ptr obj) {
    switch (DS_FIELD_R(u8, obj, 0xd)) {
        case 0: {
            volatile s32 v;
            if (DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, obj, 4), 0x148) != 0) {
                v = (s32) DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, obj, 4), 0x148), 8), 4)
                    << 12;
            } else {
                v = 0;
            }
            {
                volatile s32 *vp = &v;
                if (*vp - (MANAGER(obj) != 0 ? DS_FIELD_R(s32, MANAGER(obj), 0) : 0) > 0xa000) {
                    return;
                }
            }
            DS_FIELD_W(u16, obj, 0xe, 0x19);
            DS_FIELD_W(u8, obj, 0xd, 1);
            break;
        }
        case 1: {
            s16 c = DS_FIELD_R(s16, obj, 0x10);
            if (c > 0) {
                DS_FIELD_W(s16, obj, 0x10, c - 1);
                if (DS_FIELD_R(s16, obj, 0x10) == 0) {
                    DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, obj, 0x14), 0x5d6, 0);
                    DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, obj, 0x14), 0x84, 0);
                } else if (DS_FIELD_R(s16, obj, 0x10) == 1) {
                    DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, obj, 0x14), 0x8) |= 1;
                }
            }
            DS_FIELD_W(u16, obj, 0xe, DS_FIELD_R(u16, obj, 0xe) - 1);
            if (DS_FIELD_R(u16, obj, 0xe) != 0) {
                return;
            }
            DS_FIELD_W(u8, obj, 0xd, 2);
            func_020108f4(DS_FIELD_R(ds_ptr, obj, 4), 1, 1);
            DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, obj, 4), 0x8) &= ~0x4000;
            func_02090584(DS_FIELD_R(s32, DS_ADDR(data_0210930c), 0x68), DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, obj, 4), 0x6bd),
                          DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, obj, 4), 0x6bc));
            break;
        }
        case 2: {
            if ((DS_FIELD_R(u16, (u8 *) DS_FIELD_R(ds_ptr, obj, 4) + 0x100, 0xa8) & 0x20) == 0) {
                DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, obj, 4), 0x8) |= 2;
            }
            break;
        }
        case 3:
            break;
    }
}
