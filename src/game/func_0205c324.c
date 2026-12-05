/* Converted from lsw2-cpp (func_0205c324) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Resets a 0x30-byte control block:
 *   +0x00 .. +0x18  seven s32 words cleared in a loop
 *   +0x1C, +0x20, +0x24  three s32 words cleared
 *   +0x28, +0x2C  two u16 fields set to 0xFFFF
 *   +0x2A         one u16 field cleared
 *   +0x2E, +0x2F  two u8 fields cleared
 */
void func_0205c324(s32 a0) {
    s32 i;

    DS_FIELD_W(s32, a0, 0x1C, 0);
    DS_FIELD_W(s32, a0, 0x20, 0);
    DS_FIELD_W(s32, a0, 0x24, 0);
    DS_FIELD_W(u16, a0, 0x28, 0xffff);
    DS_FIELD_W(u16, a0, 0x2A, 0);
    DS_FIELD_W(u16, a0, 0x2C, 0xffff);
    DS_FIELD_W(u8, a0, 0x2E, 0);
    DS_FIELD_W(u8, a0, 0x2F, 0);

    for (i = 0; i < 7; i++) {
        DS_FIELD_W(s32, a0, (u32)i << 2, 0);
    }
}
