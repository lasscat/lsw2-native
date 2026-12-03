/* Converted from lsw2-cpp (func_020324d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Initialises the object pointed to by a0.
 * Offset 0x00 holds a pointer that is first set to DS_GLOBAL(s32, data_020fdbc4) and then
 * overwritten with DS_GLOBAL(s32, data_020fddf0); 0x04 receives a1; the byte fields at 0x0c
 * and 0x0d are cleared; 0x10 is cleared; 0x14 receives the low halfword of
 * a2 and the byte at 0x16 is cleared.
 */
void func_020324d4(ds_ptr a0, s32 a1, u16 a2, ...) {
    DS_FIELD_W(ds_ptr, a0, 0x0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(s32, a0, 0x4, a1);
    DS_FIELD_W(u8, a0, 0xc, 0);
    DS_FIELD_W(u8, a0, 0xd, 0);
    DS_FIELD_W(ds_ptr, a0, 0x0, DS_ADDR(data_020fddf0));
    DS_FIELD_W(s32, a0, 0x10, 0);
    DS_FIELD_W(u16, a0, 0x14, *(u16 *) &a2);
    DS_FIELD_W(u8, a0, 0x16, 0);
}
